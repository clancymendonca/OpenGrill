from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
from backend.app.core.config import settings
from backend.app.core.database import Base, engine, SessionLocal
from backend.app.routers.routers import router as api_router
from backend.app.models.models import Recipe

# Try to auto-create tables and seed default recipes on startup
try:
    Base.metadata.create_all(bind=engine)
    # Seed recipe presets
    db = SessionLocal()
    try:
        presets = [
            {"name": "Chicken", "target_temp": 74.0, "cooking_duration": 900, "flip_interval": 300, "cooking_height": 50.0, "is_custom": False},
            {"name": "Fish", "target_temp": 63.0, "cooking_duration": 450, "flip_interval": 150, "cooking_height": 50.0, "is_custom": False},
            {"name": "Paneer", "target_temp": 60.0, "cooking_duration": 360, "flip_interval": 120, "cooking_height": 50.0, "is_custom": False},
            {"name": "Vegetables", "target_temp": 65.0, "cooking_duration": 300, "flip_interval": 100, "cooking_height": 90.0, "is_custom": False},
        ]
        for p in presets:
            existing = db.query(Recipe).filter(Recipe.name == p["name"], Recipe.is_custom == False).first()
            if not existing:
                db.add(Recipe(**p))
        db.commit()
    finally:
        db.close()
except Exception as e:
    print(f"Skipping initial database creation: {e}")

app = FastAPI(
    title=settings.PROJECT_NAME,
    description="Enterprise Cloud Backend for OpenGrill devices, incorporating authentication, data logging, analytics, and predictive ML suggestions.",
    version="1.0.0",
    openapi_url=f"{settings.API_V1_STR}/openapi.json"
)

# Set up CORS middlewares for React Native mobile client and admin dashboards
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Register v1 routes router mapping
app.include_router(api_router, prefix=settings.API_V1_STR)

@app.get("/")
def read_root():
    return {
        "status": "online",
        "service": settings.PROJECT_NAME,
        "docs_url": "/docs"
    }
