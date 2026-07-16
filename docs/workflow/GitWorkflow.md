# Git Branching and Pull Request SOP

This document defines how git branching, merging, tagging, and pull requests are managed.

## 1. Branching Strategy
We use Git Flow for release tracking:
- `main`: Reflects the latest stable production release.
- `develop`: The primary branch for integration of new features.
- `feature/[ticket-id]_[short_description]`: Created off `develop` for active feature coding.
- `bugfix/[ticket-id]_[short_description]`: Created off `develop` for bug resolution.
- `release/v[version_number]`: Created off `develop` when frozen for verification.

## 2. Commit Message Convention
Commits must follow the Conventional Commits specification:
`[type]([scope]): [subject]`
- Types: `feat`, `fix`, `docs`, `style`, `refactor`, `perf`, `test`, `chore`.
- Scope examples: `firmware`, `backend`, `mobile`, `pcb`, `ci`.
- Example: `feat(firmware): add thermocouple temperature polling loop`

## 3. Pull Request Requirements
- Must compile/pass all automated GitHub Actions checks.
- Requires approval from at least one Principal/Lead engineer.
- Squashed and merged into `develop` to preserve history cleanliness.
