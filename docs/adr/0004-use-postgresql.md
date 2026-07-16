# ADR 0004: Selection of PostgreSQL for Database

## Status
Approved

## Context
Our relational schema involves users, devices, custom recipes, cooking sessions, ratings, events logs, and diagnostics. We require a robust relational database with ACID compliance and strong indexing capabilities.

## Decision
We chose **PostgreSQL** as the core database.

## Consequences
- **Advantages**:
  * Highly stable, ACID-compliant database.
  * Native support for JSONB data types, allowing clean schema evolution if telemetry fields expand.
  * Integrates well with SQLAlchemy ORM and Alembic migrations.
- **Disadvantages**:
  * Higher database server setup overhead compared to simple NoSQL options.
