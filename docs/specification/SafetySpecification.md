# Safety Specification

## 1. Purpose
Defines safety threshold levels, emergency overrides, and automatic warning routines.

## 2. Scope
Applies to physical limits, button overrides, and automated temperature checks.

## 3. Requirements
- **Thermal Safety**: Automatically lifts the grill and sounds buzzer if temperature exceeds 250°C.
- **Physical Safety**: Safety limit switch stops motors if lift travels beyond maximum heights.
- **Buzzer Alarms**: Sounds distinct beep frequencies for errors (e.g. sensor disconnected) vs cook finished.

## 4. Constraints
- The emergency stop button must immediately cut power to the motor drivers.
- Watchdog timers must reset the system if the main loop hangs for more than 5 seconds.

## 5. Future Expansion
- Gas valve safety shut-off systems if fire/flame blowout is detected.
