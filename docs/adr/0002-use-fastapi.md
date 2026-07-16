# ADR 0002: Choice of FastAPI for Cloud Backend

## Status
Approved

## Context
The cloud API server must handle async diagnostics reporting, user registrations, telemetry logs uploads, and run lightweight predictive algorithms. We need a framework that is easy to write, auto-generates documentation, and has high performance.

## Decision
We chose **FastAPI** for Python.

## Consequences
- **Advantages**:
  * Asynchronous support out-of-the-box (async/await) allows handling large numbers of concurrent device connections.
  * Standardized data validation using Pydantic, preventing dirty database imports.
  * Automatic Swagger UI generation, saving developer time.
- **Disadvantages**:
  * Python runtime has slightly higher memory usage than Go or Rust compiled options.
