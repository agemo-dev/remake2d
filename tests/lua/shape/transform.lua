local win = rmk.Window()
local tri = rmk.Triangle(win:center(), rmk.Dim2d(400))

tri:color(rmk.color.yellow)

rmk.event.onPressR:join(function()
        tri:rotate(rmk.pi / 4)
end)

rmk.event.onPressG:join(function()
        tri:scale(rmk.Fact2d(1.5, 1.5))
end)

rmk.event.onPressS:join(function()
        tri:scale(rmk.Fact2d(0.5, 0.5))
end)

rmk.event.onPressRight:join(function()
        tri:translate(rmk.Vec2d(100, 0))
end)

rmk.event.onPressLeft:join(function()
        tri:translate(rmk.Vec2d(-100, 0))
end)

rmk.event.onPressUp:join(function()
        tri:translate(rmk.Vec2d(0, -100))
end)

rmk.event.onPressDown:join(function()
        tri:translate(rmk.Vec2d(0, 100))
end)

print([[
COMMAMDES :
    - key 'R'     : rotate form 45°
    - key 'G'     : grown form 50 %
    - key 'S'     : shrank form 50 %
    - key 'UP'    : move of 100px to up
    - key 'DOWN'  : move of 100px to down
    - key 'LEFT'  : move of 100px to left
    - key 'RIGHT' : move of 100px to right
]])

rmk.loop:execute(win, function()
    win:fill(tri)
end)

rmk.loop:update()