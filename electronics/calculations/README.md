# Electrical Calculations

Save power budget sheets, thermal calculation formulas, and pull-up/pull-down resistor calculations here.

## 1-Wire Pull-Up Math
For a 3.3V VCC bus with a DS18B20 temperature sensor, a standard **4.7kΩ** pull-up resistor is used to guarantee rise times:
$$R_{pullup} = \frac{V_{cc} - V_{ol}}{I_{sink}} = \frac{3.3V - 0.4V}{4mA} \approx 725\Omega \text{ (Minimum limit)}$$
$4.7\text{k}\Omega$ balances power draw and rise-time requirements.
