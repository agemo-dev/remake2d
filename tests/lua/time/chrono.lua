local delay  = 5.0
local chrono = rmk.Chronometer()

print("elapsed must be ~", delay, "s")

chrono:start()

rmk.time.delay(delay)

chrono:stop()

print("elapsed : ", chrono:elapsedTime(), "s")