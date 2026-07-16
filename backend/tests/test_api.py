import pytest
from fastapi.testclient import TestClient
from sqlalchemy import create_engine
from sqlalchemy.orm import sessionmaker
from sqlalchemy.pool import StaticPool
from backend.app.core.database import Base, get_db
from backend.app.main import app
from backend.app.models.models import (
    User, Device, Recipe, CookingSession, Rating, Event, 
    FirmwareVersion, MaintenanceLog, TemperatureLog, DeviceDiagnostics
)

# Setup testing in-memory SQLite database
# connect_args check_same_thread and StaticPool needed for sharing in-memory connection
SQLALCHEMY_DATABASE_URL = "sqlite:///:memory:"
engine = create_engine(
    SQLALCHEMY_DATABASE_URL, 
    connect_args={"check_same_thread": False},
    poolclass=StaticPool
)
TestingSessionLocal = sessionmaker(autocommit=False, autoflush=False, bind=engine)

# Re-create database schemas for test runs
Base.metadata.create_all(bind=engine)

def override_get_db():
    db = TestingSessionLocal()
    try:
        yield db
    finally:
        db.close()

app.dependency_overrides[get_db] = override_get_db
client = TestClient(app)

@pytest.fixture(scope="module")
def user_tokens():
    # 1. Register User
    reg_response = client.post(
        "/api/v1/auth/register-user",
        json={"email": "test@example.com", "password": "securepassword", "full_name": "Test User"}
    )
    assert reg_response.status_code == 200

    # 2. Login User
    login_response = client.post(
        "/api/v1/auth/login-user",
        json={"email": "test@example.com", "password": "securepassword"}
    )
    assert login_response.status_code == 200
    data = login_response.json()
    return {
        "access_token": data["access_token"],
        "refresh_token": data["refresh_token"]
    }

@pytest.fixture(scope="module")
def device_token():
    # Login Device
    response = client.post(
        "/api/v1/auth/device-login",
        json={"device_id": "aabbccddeeff", "nickname": "Test Grill"}
    )
    assert response.status_code == 200
    data = response.json()
    return data["access_token"]

# --- AUTH AND REGISTRATION TESTS ---
def test_user_flow(user_tokens):
    headers = {"Authorization": f"Bearer {user_tokens['access_token']}"}
    
    # Verify we can list user's devices
    devices_response = client.get("/api/v1/devices", headers=headers)
    assert devices_response.status_code == 200
    assert isinstance(devices_response.json(), list)

# --- RECIPE TESTS ---
def test_recipe_creation(user_tokens):
    headers = {"Authorization": f"Bearer {user_tokens['access_token']}"}
    recipe_data = {
        "name": "Smoked Ribs",
        "target_temp": 85.0,
        "cooking_duration": 14400,
        "flip_interval": 3600,
        "cooking_height": 50.0,
        "is_custom": True
    }
    response = client.post("/api/v1/recipes", json=recipe_data, headers=headers)
    assert response.status_code == 200
    data = response.json()
    assert data["name"] == "Smoked Ribs"
    assert data["is_custom"] is True

# --- SESSION UPLOAD TESTS ---
def test_session_upload(device_token, user_tokens):
    device_headers = {"Authorization": f"Bearer {device_token}"}
    session_data = {
        "sessionId": "sess_12345",
        "startTime": 1721112000,
        "endTime": 1721112600,
        "profile": "Chicken",
        "maxTemp": 78.5,
        "minTemp": 25.0,
        "avgTemp": 68.4,
        "flipCount": 2,
        "errors": 0,
        "warnings": 1,
        "completed": True
    }
    response = client.post("/api/v1/sessions/upload", json=session_data, headers=device_headers)
    assert response.status_code == 200
    assert response.json()["session_id"] == "sess_12345"

    # Rate session
    user_headers = {"Authorization": f"Bearer {user_tokens['access_token']}"}
    rating_data = {
        "rating_val": "Perfect",
        "comments": "Delicious chicken!"
    }
    rate_resp = client.post("/api/v1/sessions/sess_12345/rating", json=rating_data, headers=user_headers)
    assert rate_resp.status_code == 200
    assert rate_resp.json()["rating_val"] == "Perfect"

# --- DIAGNOSTICS TESTS ---
def test_diagnostics_upload(device_token, user_tokens):
    device_headers = {"Authorization": f"Bearer {device_token}"}
    diag_data = {
        "freeHeap": 185200,
        "flashSize": 4194304,
        "cpuFreq": 240,
        "rssi": -65,
        "sensors": {"leftConnected": True, "rightConnected": True},
        "hall": {"top": False, "bottom": True, "mid": False},
        "maintenance": {"motorHours": 1.25, "fanHours": 3.8, "cooksCount": 5}
    }
    response = client.post("/api/v1/diagnostics/update", json=diag_data, headers=device_headers)
    assert response.status_code == 200
    assert response.json()["status"] == "success"

    # Get diagnostics (user side)
    user_headers = {"Authorization": f"Bearer {user_tokens['access_token']}"}
    get_resp = client.get("/api/v1/diagnostics/aabbccddeeff", headers=user_headers)
    assert get_resp.status_code == 200
    assert get_resp.json()["wifi_strength"] == "Good"
    assert get_resp.json()["cooks_count"] == 5

# --- ML PREDICTIONS MOCK TESTS ---
def test_ml_prediction(user_tokens):
    headers = {"Authorization": f"Bearer {user_tokens['access_token']}"}
    req_data = {
        "recipe_name": "Chicken",
        "outside_temp": 15.0,
        "target_temp": 74.0
    }
    response = client.post("/api/v1/predictions/predict", json=req_data, headers=headers)
    assert response.status_code == 200
    data = response.json()
    assert data["predicted_cooking_time"] > 0
    assert data["recommended_target_temp"] == 74.0
