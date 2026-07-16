from sqlalchemy.orm import Session
from typing import List, Optional
from datetime import datetime
from backend.app.models.models import (
    User, Device, Recipe, CookingSession, Rating, Event, 
    FirmwareVersion, MaintenanceLog, TemperatureLog, DeviceDiagnostics
)

class UserRepository:
    @staticmethod
    def get_by_id(db: Session, user_id: int) -> Optional[User]:
        return db.query(User).filter(User.id == user_id).first()

    @staticmethod
    def get_by_email(db: Session, email: str) -> Optional[User]:
        return db.query(User).filter(User.email == email).first()

    @staticmethod
    def create(db: Session, user: User) -> User:
        db.add(user)
        db.commit()
        db.refresh(user)
        return user

    @staticmethod
    def get_all(db: Session) -> List[User]:
        return db.query(User).all()

class DeviceRepository:
    @staticmethod
    def get_by_id(db: Session, db_id: int) -> Optional[Device]:
        return db.query(Device).filter(Device.id == db_id).first()

    @staticmethod
    def get_by_mac(db: Session, mac_address: str) -> Optional[Device]:
        return db.query(Device).filter(Device.device_id == mac_address).first()

    @staticmethod
    def create(db: Session, device: Device) -> Device:
        db.add(device)
        db.commit()
        db.refresh(device)
        return device

    @staticmethod
    def get_by_owner(db: Session, owner_id: int) -> List[Device]:
        return db.query(Device).filter(Device.owner_id == owner_id).all()

    @staticmethod
    def get_all(db: Session) -> List[Device]:
        return db.query(Device).all()

class RecipeRepository:
    @staticmethod
    def get_by_id(db: Session, recipe_id: int) -> Optional[Recipe]:
        return db.query(Recipe).filter(Recipe.id == recipe_id).first()

    @staticmethod
    def get_by_name(db: Session, name: str) -> Optional[Recipe]:
        return db.query(Recipe).filter(Recipe.name == name).first()

    @staticmethod
    def get_presets(db: Session) -> List[Recipe]:
        return db.query(Recipe).filter(Recipe.is_custom == False).all()

    @staticmethod
    def get_by_owner(db: Session, owner_id: int) -> List[Recipe]:
        return db.query(Recipe).filter(Recipe.owner_id == owner_id).all()

    @staticmethod
    def create(db: Session, recipe: Recipe) -> Recipe:
        db.add(recipe)
        db.commit()
        db.refresh(recipe)
        return recipe

    @staticmethod
    def get_all(db: Session) -> List[Recipe]:
        return db.query(Recipe).all()

class SessionRepository:
    @staticmethod
    def get_by_id(db: Session, session_db_id: int) -> Optional[CookingSession]:
        return db.query(CookingSession).filter(CookingSession.id == session_db_id).first()

    @staticmethod
    def get_by_session_id(db: Session, session_id: str) -> Optional[CookingSession]:
        return db.query(CookingSession).filter(CookingSession.session_id == session_id).first()

    @staticmethod
    def create(db: Session, session: CookingSession) -> CookingSession:
        db.add(session)
        db.commit()
        db.refresh(session)
        return session

    @staticmethod
    def get_by_device(db: Session, device_id: int) -> List[CookingSession]:
        return db.query(CookingSession).filter(CookingSession.device_id == device_id).all()

    @staticmethod
    def get_all(db: Session) -> List[CookingSession]:
        return db.query(CookingSession).all()

class RatingRepository:
    @staticmethod
    def create(db: Session, rating: Rating) -> Rating:
        db.add(rating)
        db.commit()
        db.refresh(rating)
        return rating

    @staticmethod
    def get_by_session(db: Session, session_id: int) -> Optional[Rating]:
        return db.query(Rating).filter(Rating.session_id == session_id).first()

class EventRepository:
    @staticmethod
    def create(db: Session, event: Event) -> Event:
        db.add(event)
        db.commit()
        db.refresh(event)
        return event

    @staticmethod
    def get_by_device(db: Session, device_id: int) -> List[Event]:
        return db.query(Event).filter(Event.device_id == device_id).all()

    @staticmethod
    def get_all(db: Session) -> List[Event]:
        return db.query(Event).all()

class DiagnosticsRepository:
    @staticmethod
    def get_by_device(db: Session, device_id: int) -> Optional[DeviceDiagnostics]:
        return db.query(DeviceDiagnostics).filter(DeviceDiagnostics.device_id == device_id).first()

    @staticmethod
    def create_or_update(db: Session, diag: DeviceDiagnostics) -> DeviceDiagnostics:
        existing = db.query(DeviceDiagnostics).filter(DeviceDiagnostics.device_id == diag.device_id).first()
        if existing:
            existing.free_heap = diag.free_heap
            existing.flash_size = diag.flash_size
            existing.cpu_freq = diag.cpu_freq
            existing.rssi = diag.rssi
            existing.left_connected = diag.left_connected
            existing.right_connected = diag.right_connected
            existing.top_hall = diag.top_hall
            existing.bottom_hall = diag.bottom_hall
            existing.mid_hall = diag.mid_hall
            existing.motor_hours = diag.motor_hours
            existing.fan_hours = diag.fan_hours
            existing.cooks_count = diag.cooks_count
            existing.cleaning_required = diag.cleaning_required
            existing.calibration_required = diag.calibration_required
            existing.updated_at = datetime.utcnow()
            db.commit()
            db.refresh(existing)
            return existing
        else:
            db.add(diag)
            db.commit()
            db.refresh(diag)
            return diag

class MaintenanceLogRepository:
    @staticmethod
    def create(db: Session, log: MaintenanceLog) -> MaintenanceLog:
        db.add(log)
        db.commit()
        db.refresh(log)
        return log

    @staticmethod
    def get_by_device(db: Session, device_id: int) -> List[MaintenanceLog]:
        return db.query(MaintenanceLog).filter(MaintenanceLog.device_id == device_id).all()

class FirmwareRepository:
    @staticmethod
    def get_latest(db: Session) -> Optional[FirmwareVersion]:
        return db.query(FirmwareVersion).order_by(FirmwareVersion.released_at.desc()).first()

    @staticmethod
    def get_by_version(db: Session, version: str) -> Optional[FirmwareVersion]:
        return db.query(FirmwareVersion).filter(FirmwareVersion.version == version).first()

    @staticmethod
    def create(db: Session, fw: FirmwareVersion) -> FirmwareVersion:
        db.add(fw)
        db.commit()
        db.refresh(fw)
        return fw
