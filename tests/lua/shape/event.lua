local win = rmk.Window()
local crl = rmk.Circle(win:center(), 300)

crl:color(rmk.color.cyan)

rmk.event.onMouseMove:join(function(coo)
    local mouse = rmk.Point(coo)
    crl:color(win:hovered() and mouse:hasIntersected(crl) and rmk.color.red or rmk.color.cyan)
end)

rmk.loop:execute(win, function()
    win:fill(crl)
end)

print("The cyan circle must turn red when you hover over it")
rmk.loop:update()