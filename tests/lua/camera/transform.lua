local win = rmk.Window()
local cam = win:camera()
local tri = rmk.DynamicBody(rmk.Triangle(win:center(), rmk.Dim2d(300)))

local tris    = {}
local winSize = win:size()

for i=1, 250 do
    local pos = rmk.random:rand(rmk.Vec2d(0), rmk.Vec2d(5000))
    table.insert(tris, rmk.Triangle(pos, rmk.Dim2d(100)))
    tris[#tris]:color(rmk.color.green)
end

rmk.event.onPressRight:join(function()
    tri:velocity(rmk.Vec2d(100, 0))
end)

rmk.event.onPressLeft:join(function()
    tri:velocity(rmk.Vec2d(-100, 0))
end)

rmk.event.onPressUp:join(function()
    tri:velocity(rmk.Vec2d(0, -100))
end)

rmk.event.onPressDown:join(function()
    tri:velocity(rmk.Vec2d(0, 100))
end)

rmk.event.onPressSpace:join(function()
    tri:velocity(rmk.Vec2d(0))
end)

rmk.event.onPressZ:join(function()
    cam:zoom(cam:zoom() + 0.5)
end)

rmk.event.onPressD:join(function()
    cam:zoom(cam:zoom() - 0.5)
end)

rmk.event.onPressG:join(function()
    cam:scale(rmk.Fact2d(1.5))
end)

rmk.event.onPressS:join(function()
    cam:scale(rmk.Fact2d(0.5))
end)

cam:follow(tri)
cam:limit(rmk.Dim2d(5000))

tri:gravity(false)
tri:color(rmk.color.yellow)

rmk.loop:execute(win, function()
    for _, t in ipairs(tris) do
        win:fill(t)
    end
    win:fill(tri)
end)

print([[
COMMANDS:
    - key 'LEFT'  : move left
    - key 'RIGHT' : move right
    - key 'UP'    : move up
    - key 'DOWN'  : move down
    - key 'SPACE' : cancel move
    - key 'Z'     : zoom camera
    - key 'D'     : dezoom camera
    - key 'G'     : grown from 50%
    - key 'S'     : shrank from 50%
]])

rmk.loop:update()