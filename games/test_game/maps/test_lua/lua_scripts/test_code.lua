function load_widgets()
    gui.newEmpty('ROOT')
    gui.setRoot('ROOT')
    gui.setColor('ROOT',Color.White)
    gui.newEmpty('CHILD')
    gui.setParent('CHILD', 'ROOT')
    gui.setColor('CHILD',Color.Cyan)
end

function resize_widgets()
    local w = window_width * points_per_pixel
    local h = window_height * points_per_pixel

    gui.setRect('ROOT', 0, 0, w, h)
    gui.setRect('CHILD', w/4, h/4, w/2, h/2)
end