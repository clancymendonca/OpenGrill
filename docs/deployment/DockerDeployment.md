# Docker Deployment Guide

This document describes how to spin up the cloud services locally using Docker.

## Running Backend and Database
To launch the FastAPI backend, PostgreSQL database, and Mosquitto MQTT broker together:
```bash
# Start all containers in background
make up
```

## Configuration Files
Compose bindings are defined under:
* `infrastructure/docker/docker-compose.yml`
* `infrastructure/nginx/nginx.conf` (reverse proxy rules)
* `infrastructure/docker/mosquitto.conf` (MQTT listeners)

## Tearing Down
```bash
# Stop and clean containers
make down
```
