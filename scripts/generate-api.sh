#!/bin/bash
# OpenGrill API Schema Exporter Script
set -e

echo "=== Exporting OpenAPI Schema to Shared Directory ==="
mkdir -p shared/api
curl -s http://localhost:8000/openapi.json > shared/api/openapi.json || echo "FastAPI server offline. Cannot download openapi.json. Please start backend first."
echo "API Contracts Saved!"
