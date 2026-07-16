from datetime import datetime, timedelta
from typing import List, Dict, Any, Optional
from sqlalchemy.orm import Session
from backend.app.core.security import verify_password, get_password_hash, create_access_token, create_refresh_token
from backend.app.repositories.repository import (
    UserRepository, DeviceRepository, RecipeRepository, SessionRepository, 
    RatingRepository, EventRepository, DiagnosticsRepository, MaintenanceLogRepository
)
from backend.app.models.models import User, Device, Recipe, CookingSession, Rating, Event, DeviceDiagnostics, MaintenanceLog
from backend.app.schemas.schemas import PredictionRequest, PredictionResponse, AnalyticsSummaryResponse, MLDatasetItem

class AuthService:
    @staticmethod
    def authenticate_user(db: Session, email: str, password: str) -> Optional[User]:
        user = UserRepository.get_by_email(db, email)
        if not user:
            return None
        if not verify_password(password, user.password_hash):
            return None
        return user

class PredictionService:
    @staticmethod
    def predict_cooking_time(req: PredictionRequest) -> PredictionResponse:
        # Mock machine learning models predictions
        # Yields slightly adjusted values depending on outdoor temp and preset target
        base_time = 600 # 10 minutes default
        if req.recipe_name.lower() == "chicken":
            base_time = 900
        elif req.recipe_name.lower() == "fish":
            base_time = 450
        elif req.recipe_name.lower() == "paneer":
            base_time = 360
        
        # Adjust time for outdoor temperature (colder weather increases cook time slightly)
        adjusted_time = int(base_time * (1.0 + (25.0 - req.outside_temp) * 0.005))
        
        # Recommend metrics based on recipe
        recommended_height = 50.0 # Mid height default
        if req.recipe_name.lower() == "vegetables":
            recommended_height = 90.0 # Raised high
        
        recommended_flip = int(adjusted_time / 3) # Flip three times throughout

        return PredictionResponse(
            predicted_cooking_time=adjusted_time,
            recommended_flip_interval=recommended_flip,
            recommended_target_temp=req.target_temp,
            recommended_cooking_height=recommended_height
        )

class SessionService:
    @staticmethod
    def process_session_upload(db: Session, dev_mac: str, data: Any) -> CookingSession:
        device = DeviceRepository.get_by_mac(db, dev_mac)
        if not device:
            # Register device on the fly
            device = Device(device_id=dev_mac, nickname=f"OpenGrill {dev_mac[-4:]}")
            DeviceRepository.create(db, device)

        # Match profile name to existing recipe preset
        recipe = RecipeRepository.get_by_name(db, data.profile)
        recipe_id = recipe.id if recipe else None

        session = CookingSession(
            session_id=data.sessionId,
            device_id=device.id,
            recipe_id=recipe_id,
            start_time=datetime.utcfromtimestamp(data.startTime),
            end_time=datetime.utcfromtimestamp(data.endTime),
            max_temp=data.maxTemp,
            min_temp=data.minTemp,
            avg_temp=data.avgTemp,
            flip_count=data.flipCount,
            errors_count=data.errors,
            warnings_count=data.warnings,
            completed=data.completed
        )
        return SessionRepository.create(db, session)

    @staticmethod
    def get_ml_dataset(db: Session) -> List[MLDatasetItem]:
        sessions = SessionRepository.get_all(db)
        dataset = []
        for s in sessions:
            recipe_name = s.recipe.name if s.recipe else "Custom"
            rating = s.rating.rating_val if s.rating else "Perfect" # default
            height = s.recipe.cooking_height if s.recipe else 50.0
            
            dataset.append(MLDatasetItem(
                recipe=recipe_name,
                outside_temp=25.0, # assumed default outdoor temp
                avg_grill_temp=s.avg_temp,
                max_grill_temp=s.max_temp,
                cooking_time=(s.end_time - s.start_time).seconds,
                flip_count=s.flip_count,
                cooking_height=height,
                user_rating=rating,
                warnings=s.warnings_count,
                errors=s.errors_count
            ))
        return dataset

class AnalyticsService:
    @staticmethod
    def get_device_analytics(db: Session, device_id: int) -> AnalyticsSummaryResponse:
        sessions = SessionRepository.get_by_device(db, device_id)
        if not sessions:
            return AnalyticsSummaryResponse(
                avg_cooking_time_seconds=0.0,
                most_used_recipe="None",
                most_common_error="None",
                session_count=0,
                success_rate=0.0,
                total_cook_hours=0.0
            )

        total_time = 0
        success_count = 0
        recipe_counts = {}
        error_counts = {}

        for s in sessions:
            duration = (s.end_time - s.start_time).seconds
            total_time += duration
            if s.completed and s.errors_count == 0:
                success_count += 1
            
            recipe_name = s.recipe.name if s.recipe else "Custom"
            recipe_counts[recipe_name] = recipe_counts.get(recipe_name, 0) + 1
            
            if s.errors_count > 0:
                error_counts["Active Faults"] = error_counts.get("Active Faults", 0) + s.errors_count

        avg_time = total_time / len(sessions)
        most_used = max(recipe_counts, key=recipe_counts.get) if recipe_counts else "None"
        common_error = max(error_counts, key=error_counts.get) if error_counts else "None"

        return AnalyticsSummaryResponse(
            avg_cooking_time_seconds=avg_time,
            most_used_recipe=most_used,
            most_common_error=common_error,
            session_count=len(sessions),
            success_rate=(success_count / len(sessions)) * 100.0,
            total_cook_hours=total_time / 3600.0
        )

class DiagnosticsService:
    @staticmethod
    def update_diagnostics(db: Session, dev_mac: str, data: Any) -> DeviceDiagnostics:
        device = DeviceRepository.get_by_mac(db, dev_mac)
        if not device:
            device = Device(device_id=dev_mac, nickname=f"OpenGrill {dev_mac[-4:]}")
            DeviceRepository.create(db, device)

        # Update last seen timestamp and status
        device.last_seen = datetime.utcnow()
        device.status = "online"
        db.commit()

        diag = DeviceDiagnostics(
            device_id=device.id,
            free_heap=data.freeHeap,
            flash_size=data.flashSize,
            cpu_freq=data.cpuFreq,
            rssi=data.rssi,
            left_connected=data.sensors.get("leftConnected", True),
            right_connected=data.sensors.get("rightConnected", True),
            top_hall=data.hall.get("top", False),
            bottom_hall=data.hall.get("bottom", False),
            mid_hall=data.hall.get("mid", False),
            motor_hours=data.maintenance.get("motorHours", 0.0),
            fan_hours=data.maintenance.get("fanHours", 0.0),
            cooks_count=int(data.maintenance.get("cooksCount", 0)),
            cleaning_required=data.maintenance.get("cooksCount", 0) >= 10,
            calibration_required=data.maintenance.get("cooksCount", 0) >= 30
        )

        # Check if maintenance log alerts should be recorded
        if diag.cleaning_required:
            log_exist = db.query(MaintenanceLog).filter(
                MaintenanceLog.device_id == device.id,
                MaintenanceLog.log_type == "cleaning_reminder"
            ).first()
            if not log_exist:
                log = MaintenanceLog(
                    device_id=device.id,
                    log_type="cleaning_reminder",
                    details="Accumulated cooks >= 10. Cleaning reminder triggered automatically."
                )
                MaintenanceLogRepository.create(db, log)

        return DiagnosticsRepository.create_or_update(db, diag)
