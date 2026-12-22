function init_windows()

    gui.initWindow(0, 480, 720, 'Main' )
    gui.initWindow(1, 480, 720, 'Secondary' )

end

function load_widgets()

    local widget_size = 512

    local root = gui.newEmpty('ROOT')
    gui.windowSetRoot("Main", root)
    gui.setColor(root,Color.White)
    for i = 0, 4 do
        local w = gui.newEmpty('ANON')
        gui.setParent(w, root)
        gui.setColor(w,Color.Cyan)
        gui.addBatched(w,'default','CHERRY_SPRITE')
        gui.setRect(w, widget_size*i, 0, 0 , widget_size )

    end
    for i = 0, 4 do
        local w = gui.newEmpty('ANON')
        gui.setParent(w, root)
        gui.setColor(w,Color.Cyan)
        gui.addSprite(w,'default','TREE_SPRITE')
        gui.setRect(w, widget_size*i, widget_size, widget_size , widget_size )

    end

    local root = gui.newEmpty('ROOT2')
    gui.windowSetRoot("Secondary", root)
    gui.setColor(root,Color.White)
    for i = 0, 4 do
        local w = gui.newEmpty('ANON')
        gui.setParent(w, root)
        gui.setColor(w,Color.Cyan)
        gui.addBatched(w,'default','CHERRY_SPRITE')
        gui.setRect(w, widget_size*i, 0, widget_size , widget_size )

    end

    for i = 0, 4 do
        local w = gui.newEmpty('ANON')
        gui.setParent(w, root)
        gui.setColor(w,Color.Cyan)
        gui.addSprite(w,'default','TREE_SPRITE')
        gui.setRect(w, widget_size*i, widget_size, widget_size , widget_size )

    end

end


function resize_widgets2(window, width, height)
    local w = width * points_per_pixel
    local h = height * points_per_pixel

    if window == 0 then
        --gui.setRect('ROOT', 0, 0, w, h)
        --gui.setRect('CHILD', 0, 0, 4096, 4096)
        --gui.setRect('CHILD2', 0, 0, w/2, h/2)
    elseif window == 1 then
        --gui.setRect('NEPHEW', 0, 0, w, h)
        --gui.setRect('GREG', w/4, h/4, w/2, h/2)
    end
end

window_height = 480
window_width = 720
points_per_pixel = 8
init_windows()

graphics.init(1024,4096,2)
graphics.newTextures('NULL','default','graphics')
graphics.newWidgetSprites('default','NULL','default')

graphics.registerTexture('default','CHERRY','CherryBlossom.png')
cherry = graphics.lookupTexture('default','CHERRY')
graphics.acquireTexture(cherry)
graphics.registerWidgetSprite('default', 'CHERRY_SPRITE', 'CHERRY',{x=0, y=0, width=320, height=400},{x=0, y=0, width=320, height=400})


graphics.registerTexture('default','TREE','Tree.png')
tree = graphics.lookupTexture('default','TREE')
graphics.acquireTexture(tree)
graphics.registerWidgetSprite('default', 'TREE_SPRITE', 'TREE',{x=0, y=0, width=300, height=450},{x=0, y=0, width=300, height=450})


load_widgets()
resize_widgets2(0, 720, 480)
--resize_widgets2(1, 720, 480)

-- gui.addSprite('CHILD','default','CHERRY_SPRITE')



