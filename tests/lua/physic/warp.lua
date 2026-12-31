local win  = rmk.Window()
local body = rmk.DynamicBody(rmk.Circle(win:center(), 200))

body:gravity(false)
body:warp(win:area())
body:color(rmk.color.red)
body:velocity(rmk.Vec2d(100, 100))

rmk.loop:execute(win, function()
    win:fill(body)
end)

print("A moving body warpped to the screen bounds")
rmk.loop:update()