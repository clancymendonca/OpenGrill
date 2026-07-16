# Local Development Guide

This document guides developers on launching the complete OpenGrill stack on their local machine.

## Prerequisites
- VS Code (with PlatformIO and Wokwi Extensions)
- Python 3.10+
- Node.js & npm (for Expo)

## 1. Run Firmware Simulator
1. Open the `/firmware` folder in a VS Code window.
2. Build the target environment:
   ```bash
   platformio run --environment esp32dev
   ```
3. Run the Wokwi simulator via the sidebar trigger.

## 2. Run Backend
1. Build python environment:
   ```bash
   cd backend
   python3 -m venv .venv
   source .venv/bin/activate
   pip install -r requirements.txt
   ```
2. Start the dev server:
   ```bash
   uvicorn app.main:app --reload --port 8000
   ```

## 3. Run Mobile App
1. Install npm packages:
   ```bash
   cd mobile
   npm install
   ```
2. Launch Metro bundler:
   ```bash
   npm run start
   ```
