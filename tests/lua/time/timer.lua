local time     = 5.0
local timer    = rmk.Timer(time)
local chrono   = rmk.Chronometer()
local continue = true

local function cond ()
    return continue
end

local function todo () end

timer.onTimeout:join(function()
    continue = false
    chrono:stop()
end)

timer:start()
chrono:start()

rmk.loop:execute(cond, todo)

print("want : ", time, "s")
rmk.loop:update()
print("get  : ", chrono:elapsedTime(), "s")