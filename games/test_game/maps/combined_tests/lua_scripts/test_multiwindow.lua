function init_windows()

    gui.initWindow(0, 480, 720, 'Main' )
    gui.initWindow(1, 480, 720, 'Secondary' )

end

function load_widgets()

    gui.newEmpty('ROOT')
    gui.windowSetRoot("Main", "ROOT")
    gui.setColor('ROOT',Color.White)
    gui.newEmpty('CHILD')
    gui.setParent('CHILD', 'ROOT')
    gui.setColor('CHILD',Color.Cyan)
    gui.newEmpty('NEPHEW')
    gui.setColor('NEPHEW',Color.Blue)
    gui.windowSetRoot("Secondary", "NEPHEW")
    gui.newEmpty('GREG')
    gui.setColor('GREG',Color.Red)
    gui.setParent('GREG', 'NEPHEW')
end

function resize_widgets()
    local w = window_width * points_per_pixel
    local h = window_height * points_per_pixel

    gui.setRect('ROOT', 0, 0, w, h)
    gui.setRect('CHILD', w/4, h/4, w/2, h/2)
    gui.setRect('NEPHEW', 0, 0, w, h)
    gui.setRect('GREG', w/4, h/4, w/2, h/2)
end

function resize_widgets2(window, width, height)
    local w = width * points_per_pixel
    local h = height * points_per_pixel

    if window == 0 then
        gui.setRect('ROOT', 0, 0, w, h)
        gui.setRect('CHILD', w/4, h/4, w/2, h/2)
    elseif window == 1 then
        gui.setRect('NEPHEW', 0, 0, w, h)
        gui.setRect('GREG', w/4, h/4, w/2, h/2)
    end
end