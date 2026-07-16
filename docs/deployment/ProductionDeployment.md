# Production Deployment Guide

This document covers deploying the backend services to AWS/GCP cloud runtimes.

## 1. Database (RDS PostgreSQL)
- Provision an RDS PostgreSQL instance (Version 15+).
- Secure instance inside private subnets; configure security groups to allow access only from ECS/Kubernetes tasks.

## 2. API Services (ECS / Cloud Run)
- Build the production Docker image using `backend/Dockerfile`.
- Push to ECR/GCR registries.
- Spin up ECS/Fargate task definitions routing requests via an Application Load Balancer with SSL certificates.

## 3. MQTT Broker (EMQX or AWS IoT Core)
- Provision high-availability EMQX instances or map connections to AWS IoT Core endpoints utilizing mutual TLS (mTLS) with client certificates on the ESP32.
