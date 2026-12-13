local win = rmk.Window()
local win2 = rmk.Window("win 2", rmk.Vec2d(1500, 0), rmk.window.size.vga)
local crl = rmk.Circle(win:center(), 300)
local crl2 = rmk.Circle(win2:center(), 300)

crl:color(rmk.color.cyan)
crl2:color(rmk.color.cyan)

rmk.event.onMouseMove:join(function(coo)
    local mouse = rmk.Point(coo)
    crl:color(win:hovered() and mouse:hasIntersected(crl) and rmk.color.red or rmk.color.cyan)
    crl2:color(win2:hovered() and mouse:hasIntersected(crl2) and rmk.color.red or rmk.color.cyan)
end)

rmk.loop:execute(win, function()
    win:clear(rmk.color.white)
    win2:clear(rmk.color.green)
    win:fill(crl)
    win2:fill(crl2)
    win2:present()
end)

rmk.loop:update()