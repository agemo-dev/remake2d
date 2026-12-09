local win  = rmk.Window()
local body = rmk.DynamicBody(rmk.Circle(win:center(), 200))

body:gravity(false)
body:color(rmk.color.red)

rmk.loop:execute(win, function()
    win:fill(body)
end)

print("A centered red circle")
rmk.loop:update()