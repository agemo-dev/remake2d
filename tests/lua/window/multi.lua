local win1 = rmk.Window("Window 1", rmk.window.pos.centered, rmk.window.size.vga)
local win2 = rmk.Window("Window 2", rmk.Vec2d(win1:center().x - win1:size().w - 50, win1:pos().y), rmk.window.size.vga)
local win3 = rmk.Window("Window 2", rmk.Vec2d(win1:center().x + win1:size().w + 50, win1:pos().y), rmk.window.size.vga)

local continue = true
local circle   = rmk.Circle(win1:center(), 400)

circle:color(rmk.color.yellow)

rmk.event.onPressC:join(function()
    continue = false
end)

rmk.event.onWindowClose:join(function(id)
    print("window '", id, "' closed")
end)

local function ran ()
    return continue
end

local function todo ()
    win1:clear(rmk.color.green)
    win2:clear(rmk.color.red)
    win3:clear(rmk.color.blue)

    win1:fill(circle)
    win2:fill(circle)
    win3:fill(circle)
end

rmk.loop:execute(ran, todo)

print("Three windows displaying a yellow circle")
rmk.loop:update()