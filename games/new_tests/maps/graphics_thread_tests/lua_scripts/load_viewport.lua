function resize_widgets2(window, width, height)
    local w = width * points_per_pixel
    local h = height * points_per_pixel

    if window == 0 then
        --gui.setRect('ROOT', 0, 0, 256, 256)
        --gui.setRect('CHILD', w/4, h/4, 256, 256)
        --gui.setRect('GRANDCHILD', w/2, h/2, 256, 256)
    elseif window == 1 then

    end
end

    points_per_pixel = 8;

    gui.newEmpty('ROOT')
    gui.windowSetRoot("MAIN", "ROOT")
    gui.setColor('ROOT',Color.White)
    gui.addPrintName('ROOT')
    gui.setRect('ROOT', 0, 0, 1500, 2048)
    gui.addWidgetSprite('ROOT','default','TREE_SPRITE')

    gui.newEmpty('CHILD')
    gui.setParent('CHILD', 'ROOT')
    gui.addPrintName('CHILD')
    gui.setRect('CHILD', 512, 512, 1500, 2048)
    gui.addWidgetSprite('CHILD','default','CHERRY_SPRITE')
    --gui.addPixelBuffer('CHILD')

    --gui.newEmpty('GRANDCHILD')
    --gui.setParent('GRANDCHILD', 'CHILD')
    --gui.addPrintName('GRANDCHILD')
    --gui.setRect('GRANDCHILD', 512, 512, 256, 256)
    --gui.addWidgetSprite('GRANDCHILD','default','CHERRY_SPRITE')
