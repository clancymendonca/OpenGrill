# OpenGrill Corporate Monorepo Makefile

.PHONY: build flash sim backend mobile test up down clean help

help:
	@echo "OpenGrill Monorepo Makefile targets:"
	@echo "  make build       - Build ESP32 firmware and check backend tests"
	@echo "  make flash       - Flash firmware to a connected physical ESP32"
	@echo "  make sim         - Run Wokwi simulation instructions"
	@echo "  make backend     - Run backend FastAPI dev server locally"
	@echo "  make mobile      - Run mobile Expo bundler locally"
	@echo "  make test        - Run backend pytest suite"
	@echo "  make up          - Start docker-compose infrastructure"
	@echo "  make down        - Stop docker-compose infrastructure"
	@echo "  make clean       - Remove compiler caches, __pycache__, and build artifacts"

build:
	./scripts/build.sh

flash:
	./scripts/flash.sh

sim:
	@echo "To simulate in VS Code, open the 'firmware/' folder and run the Wokwi extension."

backend:
	cd backend && uvicorn app.main:app --reload --port 8000

mobile:
	cd mobile && npm run start

test:
	cd backend && PYTHONPATH=. pytest tests/test_api.py

up:
	./scripts/docker-up.sh

down:
	./scripts/docker-down.sh

clean:
	@echo "=== Cleaning caches and builds ==="
	rm -rf firmware/.pio
	find . -type d -name "__pycache__" -exec rm -rf {} +
	rm -rf mobile/.expo
	@echo "Clean completed successfully."
