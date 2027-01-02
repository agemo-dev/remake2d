local windows = {}
local circles = {}

local continue = true

local function ran ()
    return continue
end

local function fillTable(count)
    local size   = rmk.Dim2d(400, 300)
    local margin = 20

    for i = 1, count do
        local x = margin + (i - 1) * (size.w + margin)

        table.insert(windows, rmk.Window("Window " .. i, rmk.Vec2d(x, 100), size))
        table.insert(circles, rmk.Circle(windows[i]:center(), 200))
    end
end

rmk.event.onPressC:join(function()
    continue = false
end)

rmk.event.onWindowClose:join(function(id)
    print("window '", id, "' closed")
end)

rmk.event.onMouseMove:join(function(coo)
    local mouse = rmk.Point(coo)

    for idx, circle in ipairs(circles) do
        if mouse:hasIntersected(circle) then
            circle:color(windows[idx]:hovered() and rmk.random:mixColor() or rmk.color.white)
        end
    end
end)

rmk.loop:execute(ran, function()
    for idx, window in ipairs(windows) do
        window:fill(circles[idx])
    end
end)

fillTable(3)
print("The circle must turn random color when you hover over it")
rmk.loop:update()