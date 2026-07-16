from datetime import datetime
from sqlalchemy import Column, Integer, String, Float, Boolean, DateTime, ForeignKey
from sqlalchemy.orm import relationship
from backend.app.core.database import Base

class User(Base):
    __tablename__ = "users"

    id = Column(Integer, primary_key=True, index=True)
    email = Column(String, unique=True, index=True, nullable=False)
    password_hash = Column(String, nullable=False)
    full_name = Column(String, nullable=True)
    role = Column(String, default="user") # 'user' or 'admin'
    is_active = Column(Boolean, default=True)
    created_at = Column(DateTime, default=datetime.utcnow)

    devices = relationship("Device", back_populates="owner")
    recipes = relationship("Recipe", back_populates="owner")

class Device(Base):
    __tablename__ = "devices"

    id = Column(Integer, primary_key=True, index=True)
    device_id = Column(String, unique=True, index=True, nullable=False) # MAC Address
    nickname = Column(String, nullable=True)
    status = Column(String, default="offline") # 'online', 'offline'
    firmware_version = Column(String, default="1.0.0")
    last_seen = Column(DateTime, default=datetime.utcnow)
    owner_id = Column(Integer, ForeignKey("users.id"), nullable=True)

    owner = relationship("User", back_populates="devices")
    sessions = relationship("CookingSession", back_populates="device")
    events = relationship("Event", back_populates="device")
    maintenance_logs = relationship("MaintenanceLog", back_populates="device")
    diagnostics = relationship("DeviceDiagnostics", back_populates="device", uselist=False)

class Recipe(Base):
    __tablename__ = "recipes"

    id = Column(Integer, primary_key=True, index=True)
    name = Column(String, nullable=False)
    target_temp = Column(Float, nullable=False)
    cooking_duration = Column(Integer, nullable=False) # in seconds
    flip_interval = Column(Integer, nullable=False)   # in seconds
    cooking_height = Column(Float, nullable=False)
    is_custom = Column(Boolean, default=False)
    owner_id = Column(Integer, ForeignKey("users.id"), nullable=True)

    owner = relationship("User", back_populates="recipes")
    sessions = relationship("CookingSession", back_populates="recipe")

class CookingSession(Base):
    __tablename__ = "cooking_sessions"

    id = Column(Integer, primary_key=True, index=True)
    session_id = Column(String, unique=True, index=True, nullable=False) # Device session uuid
    device_id = Column(Integer, ForeignKey("devices.id"), nullable=False)
    recipe_id = Column(Integer, ForeignKey("recipes.id"), nullable=True)
    start_time = Column(DateTime, nullable=False)
    end_time = Column(DateTime, nullable=False)
    max_temp = Column(Float, nullable=False)
    min_temp = Column(Float, nullable=False)
    avg_temp = Column(Float, nullable=False)
    flip_count = Column(Integer, default=0)
    errors_count = Column(Integer, default=0)
    warnings_count = Column(Integer, default=0)
    completed = Column(Boolean, default=True)
    created_at = Column(DateTime, default=datetime.utcnow)

    device = relationship("Device", back_populates="sessions")
    recipe = relationship("Recipe", back_populates="sessions")
    rating = relationship("Rating", back_populates="session", uselist=False)
    temp_logs = relationship("TemperatureLog", back_populates="session")

class Rating(Base):
    __tablename__ = "ratings"

    id = Column(Integer, primary_key=True, index=True)
    session_id = Column(Integer, ForeignKey("cooking_sessions.id"), unique=True, nullable=False)
    rating_val = Column(String, nullable=False) # 'Too Raw', 'Perfect', 'Slightly Dry', 'Too Dry', 'Burnt'
    comments = Column(String, nullable=True)
    created_at = Column(DateTime, default=datetime.utcnow)

    session = relationship("CookingSession", back_populates="rating")

class Event(Base):
    __tablename__ = "events"

    id = Column(Integer, primary_key=True, index=True)
    device_id = Column(Integer, ForeignKey("devices.id"), nullable=False)
    event_type = Column(String, nullable=False) # 'Cooking Started', 'Emergency Stop', 'Motor Jam', etc.
    details = Column(String, nullable=True)
    timestamp = Column(DateTime, default=datetime.utcnow)

    device = relationship("Device", back_populates="events")

class FirmwareVersion(Base):
    __tablename__ = "firmware_versions"

    id = Column(Integer, primary_key=True, index=True)
    version = Column(String, unique=True, index=True, nullable=False)
    binary_url = Column(String, nullable=False)
    changelog = Column(String, nullable=True)
    released_at = Column(DateTime, default=datetime.utcnow)

class MaintenanceLog(Base):
    __tablename__ = "maintenance_logs"

    id = Column(Integer, primary_key=True, index=True)
    device_id = Column(Integer, ForeignKey("devices.id"), nullable=False)
    log_type = Column(String, nullable=False) # 'cleaning', 'calibration', 'repair'
    logged_at = Column(DateTime, default=datetime.utcnow)
    details = Column(String, nullable=True)

    device = relationship("Device", back_populates="maintenance_logs")

class TemperatureLog(Base):
    __tablename__ = "temperature_logs"

    id = Column(Integer, primary_key=True, index=True)
    session_id = Column(Integer, ForeignKey("cooking_sessions.id"), nullable=False)
    timestamp = Column(DateTime, default=datetime.utcnow)
    left_temp = Column(Float, nullable=False)
    right_temp = Column(Float, nullable=False)
    avg_temp = Column(Float, nullable=False)

    session = relationship("CookingSession", back_populates="temp_logs")

class DeviceDiagnostics(Base):
    __tablename__ = "device_diagnostics"

    id = Column(Integer, primary_key=True, index=True)
    device_id = Column(Integer, ForeignKey("devices.id"), unique=True, nullable=False)
    free_heap = Column(Integer, default=0)
    flash_size = Column(Integer, default=0)
    cpu_freq = Column(Integer, default=0)
    rssi = Column(Integer, default=0)
    left_connected = Column(Boolean, default=True)
    right_connected = Column(Boolean, default=True)
    top_hall = Column(Boolean, default=False)
    bottom_hall = Column(Boolean, default=False)
    mid_hall = Column(Boolean, default=False)
    motor_hours = Column(Float, default=0.0)
    fan_hours = Column(Float, default=0.0)
    cooks_count = Column(Integer, default=0)
    cleaning_required = Column(Boolean, default=False)
    calibration_required = Column(Boolean, default=False)
    updated_at = Column(DateTime, default=datetime.utcnow, onupdate=datetime.utcnow)

    device = relationship("Device", back_populates="diagnostics")
