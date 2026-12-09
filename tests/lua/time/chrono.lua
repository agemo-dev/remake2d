local chrono = rmk.Chronometer()

print("elapsed must be ~5s")

chrono:start()

rmk.time.delay(5)

chrono:stop()

print("elapsed : ", chrono:elapsedTime(), "seconds")