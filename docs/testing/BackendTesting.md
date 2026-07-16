# Backend Testing Guide

This document describes how to execute the FastAPI test suite.

## 1. Pytest Architecture
Tests are implemented using **Pytest** and **HTTPX TestClient**. Database queries are redirected to an in-memory SQLite database to keep tests decoupled from external PostgreSQL database requirements:
- File location: `backend/tests/test_api.py`

## 2. Execute Tests
Run the test target from the root directory:
```bash
make test
```
Or execute directly inside the `backend/` folder:
```bash
cd backend
PYTHONPATH=. pytest tests/test_api.py
```
