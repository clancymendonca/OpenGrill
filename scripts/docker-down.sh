#!/bin/bash
# OpenGrill Infrastructure Container Shutdown Script
set -e

echo "=== Stopping OpenGrill Docker Containers ==="
docker-compose -f infrastructure/docker/docker-compose.yml down
echo "Containers stopped successfully!"
