#!/bin/bash
# OpenGrill Infrastructure Container Startup Script
set -e

echo "=== Launching OpenGrill Docker Containers ==="
docker-compose -f infrastructure/docker/docker-compose.yml up -d
echo "Containers running successfully!"
