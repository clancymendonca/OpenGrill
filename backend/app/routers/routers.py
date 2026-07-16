from fastapi import APIRouter, Depends, HTTPException, status
from fastapi.security import HTTPBearer, HTTPAuthorizationCredentials
from sqlalchemy.orm import Session
from typing import List, Optional
from datetime import datetime, timedelta

from backend.app.core.database import get_db
from backend.app.core.config import settings
from backend.app.core.security import get_password_hash, decode_token, create_access_token, create_refresh_token
from backend.app.models.models import User, Device, Recipe, CookingSession, Rating, Event, DeviceDiagnostics, MaintenanceLog
from backend.app.repositories.repository import (
    UserRepository, DeviceRepository, RecipeRepository, SessionRepository, 
    RatingRepository, EventRepository, DiagnosticsRepository, MaintenanceLogRepository
)
from backend.app.services.services import (
    AuthService, PredictionService, SessionService, AnalyticsService, DiagnosticsService
)
from backend.app.schemas.schemas import (
    UserCreate, UserResponse, Token, DeviceCreate, DeviceResponse, DeviceDiagnosticsUpdate,
    RecipeCreate, RecipeResponse, SessionCreate, SessionResponse, RatingCreate, RatingResponse,
    MLDatasetItem, PredictionRequest, PredictionResponse, CameraFrameCreate, CameraFrameAnalysisResponse,
    DiagnosticsResponse, AnalyticsSummaryResponse, EventResponse
)

router = APIRouter()
security = HTTPBearer()

def get_current_user(token: HTTPAuthorizationCredentials = Depends(security), db: Session = Depends(get_db)) -> User:
    payload = decode_token(token.credentials)
    email = payload.get("sub")
    token_type = payload.get("type")
    if not email or token_type != "access":
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Could not validate credentials",
            headers={"WWW-Authenticate": "Bearer"},
        )
    user = UserRepository.get_by_email(db, email)
    if not user:
        raise HTTPException(status_code=status.HTTP_404_NOT_FOUND, detail="User not found")
    return user

def get_current_admin(current_user: User = Depends(get_current_user)) -> User:
    if current_user.role != "admin":
        raise HTTPException(status_code=status.HTTP_403_FORBIDDEN, detail="Not enough privileges")
    return current_user

# --- AUTH ROUTERS ---
@router.post("/auth/register-user", response_model=UserResponse)
def register_user(user_in: UserCreate, db: Session = Depends(get_db)):
    db_user = UserRepository.get_by_email(db, user_in.email)
    if db_user:
        raise HTTPException(status_code=400, detail="Email already registered")
    
    # Assign admin rule if email is admin@opengrill.com
    role = "admin" if user_in.email == "admin@opengrill.com" else "user"
    user = User(
        email=user_in.email,
        password_hash=get_password_hash(user_in.password),
        full_name=user_in.full_name,
        role=role,
        is_active=True
    )
    return UserRepository.create(db, user)

@router.post("/auth/login-user", response_model=Token)
def login_user(user_in: UserCreate, db: Session = Depends(get_db)):
    user = AuthService.authenticate_user(db, user_in.email, user_in.password)
    if not user:
        raise HTTPException(status_code=400, detail="Incorrect email or password")
    
    access_token = create_access_token(user.email)
    refresh_token = create_refresh_token(user.email)
    return Token(access_token=access_token, refresh_token=refresh_token)

@router.post("/auth/device-login", response_model=Token)
def device_login(device_in: DeviceCreate, db: Session = Depends(get_db)):
    # Authenticate via Unique MAC address. Register device if not found.
    device = DeviceRepository.get_by_mac(db, device_in.device_id)
    if not device:
        device = Device(
            device_id=device_in.device_id,
            nickname=device_in.nickname or f"OpenGrill {device_in.device_id[-4:]}",
            status="online"
        )
        DeviceRepository.create(db, device)
    
    # Issue JWT tokens for the device using device_id as subject
    access = create_access_token(device.device_id)
    refresh = create_refresh_token(device.device_id)
    return Token(access_token=access, refresh_token=refresh)

@router.post("/auth/refresh", response_model=Token)
def refresh_token(refresh_tok_in: dict, db: Session = Depends(get_db)):
    token = refresh_tok_in.get("refresh_token")
    if not token:
        raise HTTPException(status_code=400, detail="Missing refresh token")
    
    payload = decode_token(token)
    sub = payload.get("sub")
    tok_type = payload.get("type")
    if not sub or tok_type != "refresh":
        raise HTTPException(status_code=401, detail="Invalid refresh token")
    
    access = create_access_token(sub)
    refresh = create_refresh_token(sub)
    return Token(access_token=access, refresh_token=refresh)

# --- DEVICES ROUTERS ---
@router.get("/devices", response_model=List[DeviceResponse])
def get_user_devices(current_user: User = Depends(get_current_user), db: Session = Depends(get_db)):
    return DeviceRepository.get_by_owner(db, current_user.id)

@router.post("/devices/register", response_model=DeviceResponse)
def register_device(device_mac: str, nickname: str, current_user: User = Depends(get_current_user), db: Session = Depends(get_db)):
    device = DeviceRepository.get_by_mac(db, device_mac)
    if not device:
        device = Device(device_id=device_mac, nickname=nickname, owner_id=current_user.id)
        return DeviceRepository.create(db, device)
    
    device.owner_id = current_user.id
    device.nickname = nickname
    db.commit()
    db.refresh(device)
    return device

# --- RECIPE ROUTERS ---
@router.get("/recipes", response_model=List[RecipeResponse])
def list_recipes(current_user: User = Depends(get_current_user), db: Session = Depends(get_db)):
    presets = RecipeRepository.get_presets(db)
    custom = RecipeRepository.get_by_owner(db, current_user.id)
    return presets + custom

@router.post("/recipes", response_model=RecipeResponse)
def create_recipe(recipe_in: RecipeCreate, current_user: User = Depends(get_current_user), db: Session = Depends(get_db)):
    recipe = Recipe(
        name=recipe_in.name,
        target_temp=recipe_in.target_temp,
        cooking_duration=recipe_in.cooking_duration,
        flip_interval=recipe_in.flip_interval,
        cooking_height=recipe_in.cooking_height,
        is_custom=recipe_in.is_custom,
        owner_id=current_user.id
    )
    return RecipeRepository.create(db, recipe)

# --- COOKING SESSIONS ROUTERS ---
@router.post("/sessions/upload", response_model=SessionResponse)
def upload_session(session_in: SessionCreate, token: HTTPAuthorizationCredentials = Depends(security), db: Session = Depends(get_db)):
    # Decode device MAC from JWT authorization token
    payload = decode_token(token.credentials)
    device_mac = payload.get("sub")
    if not device_mac:
        raise HTTPException(status_code=401, detail="Invalid device signature token")
    
    return SessionService.process_session_upload(db, device_mac, session_in)

@router.post("/sessions/{session_id}/rating", response_model=RatingResponse)
def rate_session(session_id: str, rating_in: RatingCreate, current_user: User = Depends(get_current_user), db: Session = Depends(get_db)):
    session = SessionRepository.get_by_session_id(db, session_id)
    if not session:
        raise HTTPException(status_code=404, detail="Cooking session not found")
    
    rating = Rating(
        session_id=session.id,
        rating_val=rating_in.rating_val,
        comments=rating_in.comments
    )
    return RatingRepository.create(db, rating)

# --- MACHINE LEARNING DATASET (ADMIN ONLY) ---
@router.get("/sessions/ml-dataset", response_model=List[MLDatasetItem])
def get_ml_dataset(admin: User = Depends(get_current_admin), db: Session = Depends(get_db)):
    return SessionService.get_ml_dataset(db)

# --- PREDICTIONS ROUTER (PLACEHOLDERS) ---
@router.post("/predictions/predict", response_model=PredictionResponse)
def predict_cooking_parameters(req: PredictionRequest, current_user: User = Depends(get_current_user)):
    return PredictionService.predict_cooking_time(req)

# --- CAMERA STREAMS (CAMERA READY PLACEHOLDERS) ---
@router.post("/camera/session/{session_id}/frame", response_model=CameraFrameAnalysisResponse)
def upload_camera_frame(session_id: str, req: CameraFrameCreate, current_user: User = Depends(get_current_user)):
    # Placeholders for future Browning detection and Smoke density models
    # Returns dummy detection analytics score
    return CameraFrameAnalysisResponse(
        frame_id=f"frame_{int(datetime.utcnow().timestamp())}",
        timestamp=req.timestamp,
        food_class="chicken_breast",
        browning_score=0.45,
        smoke_density=0.08,
        burn_detected=False,
        action_recommended="KEEP_COOKING"
    )

# --- DIAGNOSTICS & MAINTENANCE ROUTERS ---
@router.post("/diagnostics/update")
def update_diagnostics(diag_in: DeviceDiagnosticsUpdate, token: HTTPAuthorizationCredentials = Depends(security), db: Session = Depends(get_db)):
    payload = decode_token(token.credentials)
    device_mac = payload.get("sub")
    if not device_mac:
        raise HTTPException(status_code=401, detail="Invalid token subject")
    
    DiagnosticsService.update_diagnostics(db, device_mac, diag_in)
    return {"status": "success", "message": "Diagnostics logged successfully"}

@router.get("/diagnostics/{device_mac}", response_model=DiagnosticsResponse)
def get_diagnostics(device_mac: str, current_user: User = Depends(get_current_user), db: Session = Depends(get_db)):
    device = DeviceRepository.get_by_mac(db, device_mac)
    if not device:
        raise HTTPException(status_code=404, detail="Device not registered")
    
    diag = DiagnosticsRepository.get_by_device(db, device.id)
    if not diag:
        raise HTTPException(status_code=404, detail="No diagnostic data logged yet")

    rssi_text = "Good" if diag.rssi >= -67 else ("Moderate" if diag.rssi >= -80 else "Poor")
    heap_text = f"Free Heap: {diag.free_heap} bytes"
    flash_text = f"Size: {diag.flash_size / (1024*1024):.1f} MB"
    sensor_text = "Left OK, Right OK" if (diag.left_connected and diag.right_connected) else "Sensor error"
    
    motor_text = "LOW"
    if diag.top_hall: motor_text = "HIGH"
    elif diag.mid_hall: motor_text = "MID"

    hall_text = f"Top: {'OK' if diag.top_hall else 'OFF'}, Mid: {'OK' if diag.mid_hall else 'OFF'}, Bottom: {'OK' if diag.bottom_hall else 'OFF'}"

    return DiagnosticsResponse(
        device_id=device.device_id,
        wifi_strength=rssi_text,
        memory_usage=heap_text,
        flash_usage=flash_text,
        cpu_freq=f"{diag.cpu_freq} MHz",
        sensor_status=sensor_text,
        motor_status=motor_text,
        hall_sensor_status=hall_text,
        motor_hours=diag.motor_hours,
        fan_hours=diag.fan_hours,
        cooks_count=diag.cooks_count,
        cleaning_required=diag.cleaning_required,
        calibration_required=diag.calibration_required
    )

# --- ANALYTICS ROUTER ---
@router.get("/analytics/{device_mac}", response_model=AnalyticsSummaryResponse)
def get_analytics(device_mac: str, current_user: User = Depends(get_current_user), db: Session = Depends(get_db)):
    device = DeviceRepository.get_by_mac(db, device_mac)
    if not device:
        raise HTTPException(status_code=404, detail="Device not found")
    return AnalyticsService.get_device_analytics(db, device.id)

# --- ADMIN ROUTERS ---
@router.get("/admin/audit-logs", response_model=List[EventResponse])
def get_audit_logs(admin: User = Depends(get_current_admin), db: Session = Depends(get_db)):
    return EventRepository.get_all(db)
