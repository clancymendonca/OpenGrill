---
name: "🐍 Backend API Issue"
about: Report FastAPI, PostgreSQL, or MQTT broker integration errors
title: "[BACKEND] "
labels: ["backend", "api"]
assignees: []
---

## Description
A clear and concise description of the backend API issue, database migration failures, or MQTT broker syncing issues.

## Environment Details
- **Python Version**: (e.g. 3.10.12)
- **Database Engine**: (e.g. PostgreSQL 15, local or Docker)
- **Broker**: (e.g. Mosquitto, local docker)
- **OS**: (e.g. Linux, macOS, WSL)

## Steps to Reproduce
1. Start containers and backend dev server via `make up && make backend`
2. Send request to endpoint '...'
3. See response/error logs

## Backend Exception Stack Trace / Logs
Paste your FastAPI server traceback logs or Docker container logs here.
```text
[Paste backend logs here]
```

## Expected Behavior
What should the API endpoint return or database query do?
