# OpenGrill Cloud Backend API

This directory contains the FastAPI-based web backend, providing database connectivity, JWT token security, diagnostics logging, statistical cooking analytics, and predictive recommendations.

## Core Stack

- **Framework**: [FastAPI](https://fastapi.tiangolo.com/)
- **Database ORM**: [SQLAlchemy](https://www.sqlalchemy.org/)
- **Migrations**: [Alembic](https://alembic.otasa.org/)
- **Data Validation**: [Pydantic v2](https://docs.pydantic.dev/)
- **Security**: JWT tokens and Bearer authentication signatures

---

## Getting Started

### 1. Setup Environment and Dependencies
First, create a Python virtual environment and install the required modules:
```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

### 2. Configure Database Connections
Update PostgreSQL connection details inside `app/core/config.py` or set environment variables:
```bash
export POSTGRES_SERVER=localhost
export POSTGRES_USER=postgres
export POSTGRES_PASSWORD=your_secure_password
export POSTGRES_DB=opengrill
```

### 3. Run FastAPI server
```bash
uvicorn app.main:app --reload --port 8000
```
Interactive Swagger API documentation will be available at [http://localhost:8000/docs](http://localhost:8000/docs).

---

## Testing

API testing is performed using Pytest. An in-memory SQLite database is initialized automatically to bypass local PostgreSQL setups:
```bash
# Execute unit and integration tests
PYTHONPATH=. pytest tests/test_api.py
```
