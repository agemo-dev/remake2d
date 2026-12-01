local win = rmk.Window()
local crl = rmk.Circle(win:center(), 400)

crl:color(rmk.color.cyan)

rmk.event.onMouseMove:join(function(coo)
    mouse = rmk.Point(coo)
    if mouse:hasIntersected(crl) then
        crl:color(rmk.color.red)
    else
        crl:color(rmk.color.cyan)
    end
end)

rmk.loop:execute(win, function()
    win:fill(crl)
end)

rmk.loop:update()