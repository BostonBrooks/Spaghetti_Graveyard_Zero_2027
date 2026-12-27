    gui.newEmpty('ROOT')
    gui.windowSetRoot("MAIN", "ROOT")
    gui.setColor('ROOT',Color.White)
    --gui.addTest('ROOT')
    gui.setRect('ROOT', 0, 0, 256, 256)
    gui.addSprite('ROOT','default','CHERRY_SPRITE')

local size = 512 * 8;

    gui.newEmpty('CHILD')
    gui.setParent('CHILD', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD', 256, 256, size, size)
    gui.addSprite('CHILD','default','CHERRY_SPRITE')

    for i = 1, 10000 do
        gui.addSprite('CHILD','default','CHERRY_SPRITE')
    end