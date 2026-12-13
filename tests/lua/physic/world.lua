local win   = rmk.Window()
local shp1  = rmk.Circle(rmk.Vec2d(300, 500), 300)
local shp2  = rmk.Circle(rmk.Vec2d(900, 500), 200)
local body1 = rmk.DynamicBody(shp1)
local body2 = rmk.DynamicBody(shp2)

rmk.event.onPressUp:join(function()
    body1:jump(600)
end)

rmk.event.onPressDown:join(function()
    body1:jump(-600)
end)

rmk.event.onPressRight:join(function()
    body1:push(rmk.Vec2d(600, 0))
end)

rmk.event.onPressLeft:join(function()
    body1:push(rmk.Vec2d(-600, 0))
end)

rmk.physics:world(win:area())

body1:color(rmk.color.red)
body2:color(rmk.color.cyan)

body1:mass(1)
body1:bounce(0.7)

rmk.loop:execute(win, function()
    win:fill(body1)
    win:fill(body2)
end)

print([[
COMMANDES:
    - key 'UP'    : jump up
    - key 'DOWN'  : jump down
    - key 'LEFT'  : push left
    - key 'RIGHT' : push right
]])

rmk.loop:update()