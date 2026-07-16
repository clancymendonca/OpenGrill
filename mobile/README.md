# OpenGrill Mobile Application

This directory contains the React Native/Expo client application for managing the OpenGrill platform.

## Technology Stack

- **Framework**: [Expo](https://expo.dev/) (React Native)
- **Language**: TypeScript
- **Navigation**: React Navigation Tab & Stack Layout
- **API State Manager**: [TanStack Query v5](https://tanstack.com/query/latest)
- **Local App State**: [Zustand](https://github.com/pmndrs/zustand)

---

## Directory Map

```text
mobile/
├── src/
│   ├── services/
│   │   └── api.ts          # Axios/Fetch client wrapper with simulated fallback
│   ├── store/
│   │   └── useAppStore.ts  # Zustand global store (Device MAC, auth tokens)
│   ├── hooks/
│   │   ├── useDiagnostics.ts # TanStack Query diagnostics cache polling
│   │   ├── useAnalytics.ts   # TanStack Query statistics caching
│   │   └── useRecipes.ts     # TanStack Query presets loading and publishing
│   └── App.tsx             # Navigation entry point and tabs mapping
├── tsconfig.json           # TypeScript configuration
└── package.json            # NPM dependencies list
```

---

## Getting Started

### 1. Install Dependencies
```bash
npm install
```

### 2. Launch Dev Client
Start the metro bundler and connect a physical device or emulator:
```bash
# Start bundler
npm run start

# Launch on iOS Simulator
npm run ios

# Launch on Android Emulator
npm run android
```
