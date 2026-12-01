local win = rmk.Window()
local crl = rmk.Circle(win:center(), 400)
local draw = false
local fill = true

rmk.event.onPressF:join(function()
    fill = not fill
end)

rmk.event.onPressD:join(function()
    draw = not draw
end)

rmk.loop:execute(win, function()
    if fill then
        crl:color(rmk.color.cyan)
        win:fill(crl)
    end
    if draw then
        crl:color(rmk.color.red)
        win:draw(crl)
    end
end)

print([[
    COMMANDES:
    - key 'F' : fill/unfill circle
    - key 'D' : draw/erase circle
]])

rmk.loop:update()