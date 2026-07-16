# Issue Tracking and Defect Management SOP

This document outlines how bugs, engineering change requests, and manufacturing anomalies are tracked and triaged.

## 1. Issue Creation
All defects, feature requests, and system anomalies must be logged in the issue tracker (e.g. GitHub Issues, Jira).
- **Required fields**: Title, Component (firmware, pcb, API, mobile), Steps to Reproduce, Expected Behavior, Actual Behavior, and Priority (Critical, High, Medium, Low).

## 2. Triage Process
- Triage meetings are conducted weekly by the Product Development Lead and Lead Engineers.
- Critical priority bugs (e.g. boot loops, thermal sensor failures, security exploits) block current releases and must be assigned immediately.

## 3. Defect Closure
An issue is marked resolved ONLY after:
- The fixing commit is merged into `develop`.
- A verification test report is logged in `validation/` confirming the bug is resolved.
