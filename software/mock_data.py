import random, time
# Hardware-free soil and climate telemetry simulator.
while True:
    soil = max(0, min(100, random.gauss(42, 8)))
    temp = random.gauss(29, 1.5)
    rh = max(20, min(95, random.gauss(62, 5)))
    pump = soil < 35
    print({"soil_percent": round(soil,1), "temperature_c": round(temp,1), "humidity_percent": round(rh,1), "pump": pump})
    time.sleep(2)
