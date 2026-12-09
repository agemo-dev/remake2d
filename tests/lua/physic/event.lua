local win    = rmk.Window()
local wsize  = win:size()
local bodies = {}

local function genBodies (count)
    for i = 1, count do
        local rpos   = rmk.random:rand(rmk.Vec2d(0), rmk.Vec2d(wsize.w, wsize.h))
        local rclr   = rmk.random:mixColor(1.0, 0.5)
        local tmpcrl = rmk.Circle(rpos, 20)
        bodies[i]    = rmk.DynamicBody(tmpcrl)
        bodies[i]:color(rclr)
        bodies[i]:mass(1.0)
        bodies[i]:bounce(1.0)
    end
end

rmk.event.onPressS:join(function()
    win:close()
end)

rmk.event.onPressA:join(function()
    genBodies(1)
end)

rmk.physics:world(win:area())

rmk.loop:execute(win, function()
    for _, e in ipairs(bodies) do
        win:fill(e)
    end
end)

rmk.loop:update()q