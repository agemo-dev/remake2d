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

cam:follow(tri)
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
]])

rmk.loop:update()