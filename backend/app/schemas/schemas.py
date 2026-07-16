from pydantic import BaseModel, EmailStr
from typing import Optional, List, Dict
from datetime import datetime

# --- USER SCHEMAS ---
class UserBase(BaseModel):
    email: EmailStr
    full_name: Optional[str] = None

class UserCreate(UserBase):
    password: str

class UserResponse(UserBase):
    id: int
    role: str
    is_active: bool
    created_at: datetime

    class Config:
        from_attributes = True

class Token(BaseModel):
    access_token: str
    refresh_token: str
    token_type: str = "bearer"
    expires_in: int = 3600

class TokenPayload(BaseModel):
    sub: Optional[str] = None
    type: Optional[str] = None

# --- DEVICE SCHEMAS ---
class DeviceBase(BaseModel):
    device_id: str
    nickname: Optional[str] = None

class DeviceCreate(DeviceBase):
    pass

class DeviceResponse(DeviceBase):
    id: int
    status: str
    firmware_version: str
    last_seen: datetime
    owner_id: Optional[int]

    class Config:
        from_attributes = True

class DeviceDiagnosticsUpdate(BaseModel):
    freeHeap: int
    flashSize: int
    cpuFreq: int
    rssi: int
    sensors: Dict[str, bool] # {"leftConnected": bool, "rightConnected": bool}
    hall: Dict[str, bool]    # {"top": bool, "bottom": bool, "mid": bool}
    maintenance: Dict[str, float] # {"motorHours": float, "fanHours": float, "cooksCount": int}

# --- RECIPE SCHEMAS ---
class RecipeBase(BaseModel):
    name: str
    target_temp: float
    cooking_duration: int
    flip_interval: int
    cooking_height: float

class RecipeCreate(RecipeBase):
    is_custom: bool = True

class RecipeResponse(RecipeBase):
    id: int
    is_custom: bool
    owner_id: Optional[int]

    class Config:
        from_attributes = True

# --- COOKING SESSION SCHEMAS ---
class SessionCreate(BaseModel):
    sessionId: str
    startTime: int  # timestamp seconds
    endTime: int    # timestamp seconds
    profile: str
    maxTemp: float
    minTemp: float
    avgTemp: float
    flipCount: int
    errors: int
    warnings: int
    completed: bool

class SessionResponse(BaseModel):
    id: int
    session_id: str
    device_id: int
    recipe_id: Optional[int]
    start_time: datetime
    end_time: datetime
    max_temp: float
    min_temp: float
    avg_temp: float
    flip_count: int
    errors_count: int
    warnings_count: int
    completed: bool

    class Config:
        from_attributes = True

# --- RATING & FEEDBACK SCHEMAS ---
class RatingCreate(BaseModel):
    rating_val: str # 'Too Raw', 'Perfect', 'Slightly Dry', 'Too Dry', 'Burnt'
    comments: Optional[str] = None

class RatingResponse(BaseModel):
    id: int
    session_id: int
    rating_val: str
    comments: Optional[str]
    created_at: datetime

    class Config:
        from_attributes = True

# --- EVENT SCHEMAS ---
class EventResponse(BaseModel):
    id: int
    device_id: int
    event_type: str
    details: Optional[str]
    timestamp: datetime

    class Config:
        from_attributes = True

# --- MACHINE LEARNING READY SCHEMAS ---
class MLDatasetItem(BaseModel):
    recipe: str
    outside_temp: Optional[float] = 25.0
    avg_grill_temp: float
    max_grill_temp: float
    cooking_time: int
    flip_count: int
    cooking_height: float
    user_rating: Optional[str] = None
    warnings: int
    errors: int

# --- PREDICTION SCHEMAS (MOCKS) ---
class PredictionRequest(BaseModel):
    recipe_name: str
    outside_temp: float = 25.0
    target_temp: float

class PredictionResponse(BaseModel):
    predicted_cooking_time: int       # seconds
    recommended_flip_interval: int    # seconds
    recommended_target_temp: float    # Celsius
    recommended_cooking_height: float # Angle degrees

# --- CAMERA SCHEMAS (CAMERA READY ARCHITECTURE) ---
class CameraFrameCreate(BaseModel):
    camera_id: str
    timestamp: datetime
    width: int
    height: int
    exposure_ms: int
    image_base64: str # Mock payload for image upload

class CameraFrameAnalysisResponse(BaseModel):
    frame_id: str
    timestamp: datetime
    food_class: str
    browning_score: float # 0.0 - 1.0 browning index
    smoke_density: float  # 0.0 - 1.0 smoke index
    burn_detected: bool
    action_recommended: str # 'FLIP', 'LIFT', 'KEEP_COOKING', 'ALERT'

# --- DIAGNOSTICS & MAINTENANCE SCHEMAS ---
class DiagnosticsResponse(BaseModel):
    device_id: str
    wifi_strength: str
    memory_usage: str # e.g. "Free Heap: X bytes"
    flash_usage: str
    cpu_freq: str
    sensor_status: str # e.g. "Left OK, Right OK"
    motor_status: str  # e.g. "LOW", "HIGH"
    hall_sensor_status: str
    motor_hours: float
    fan_hours: float
    cooks_count: int
    cleaning_required: bool
    calibration_required: bool

class MaintenanceLogResponse(BaseModel):
    id: int
    device_id: int
    log_type: str
    logged_at: datetime
    details: Optional[str]

    class Config:
        from_attributes = True

# --- ANALYTICS SUMMARY SCHEMAS ---
class AnalyticsSummaryResponse(BaseModel):
    avg_cooking_time_seconds: float
    most_used_recipe: str
    most_common_error: Optional[str]
    session_count: int
    success_rate: float
    total_cook_hours: float
