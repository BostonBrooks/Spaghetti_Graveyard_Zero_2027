function load_widgets()
    gui.newEmpty('ROOT')
    gui.setRoot('ROOT')
    gui.setColor('ROOT',Color.White)
    gui.newEmpty('CHILD')
    gui.setParent('CHILD', 'ROOT')
    gui.setColor('CHILD',Color.Cyan)
end

function resize_widgets()

    gui.setRect('ROOT',0,0,window_width*points_per_pixel,window_height*points_per_pixel)
    gui.setRect('CHILD',window_width*points_per_pixel/4,window_height*points_per_pixel/4,window_width*points_per_pixel/2,window_height*points_per_pixel/2)
end
