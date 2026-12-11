# Practice exercise answer hints

## 1. Easy — Print raw soil ADC readings.
Hint: Read analogRead(SOIL_PIN) and print the integer.

## 2. Easy — Change the sampling interval to five seconds.
Hint: Replace delay(2000) with delay(5000).

## 3. Easy — Keep pump OFF at startup.
Hint: Set relay output to its inactive level before sensor reads.

## 4. Medium — Add a three-sample moving average.
Hint: Store recent ADC values in a fixed-size array.

## 5. Medium — Publish moisture and temperature over MQTT.
Hint: Use a broker client and JSON payload; reconnect safely.

## 6. Medium — Add a manual override command.
Hint: Define a separate mode variable and topic.

## 7. Challenge — Add tank-empty protection with a float switch.
Hint: Pump must be inhibited if tank-empty input is active.

## 8. Challenge — Log daily irrigation duration.
Hint: Accumulate millis deltas and reset at a defined day boundary.

## 9. Challenge — Design fail-safe sensor-disconnect behaviour.
Hint: Detect implausible readings and force pump OFF.
