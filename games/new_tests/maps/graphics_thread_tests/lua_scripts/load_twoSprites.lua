    gui.newEmpty('ROOT')
    gui.windowSetRoot("MAIN", "ROOT")
    gui.setColor('ROOT',Color.White)
    --gui.addTest('ROOT')
    gui.setRect('ROOT', 0, 0, 2048, 2048)
    gui.addSprite('ROOT','default','TREE_SPRITE')

    gui.newEmpty('CHILD')
    gui.setParent('CHILD', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD', 2048, 0, 2048, 2048)
    gui.addSprite('CHILD','default','CHERRY_SPRITE')

