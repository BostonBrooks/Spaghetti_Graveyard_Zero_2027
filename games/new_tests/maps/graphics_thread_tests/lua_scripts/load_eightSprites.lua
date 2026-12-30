    gui.newEmpty('ROOT')
    gui.windowSetRoot("MAIN", "ROOT")
    gui.setColor('ROOT',Color.White)
    --gui.addTest('ROOT')
    gui.setRect('ROOT', 0, 0, 1024, 1024)
    gui.addWorldSprite('ROOT','default','TREE_SPRITE')

    gui.newEmpty('CHILD')
    gui.setParent('CHILD', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD', 1024, 0, 1024, 1024)
    gui.addWidgetSprite('CHILD','default','CHERRY_SPRITE')


    gui.newEmpty('CHILD2')
    gui.setParent('CHILD2', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD2', 2048, 0, 1024, 1024)
    gui.addWorldSprite('CHILD2','default','CHERRY_SPRITE_A')


    gui.newEmpty('CHILD3')
    gui.setParent('CHILD3', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD3', 3072, 0, 1024, 1024)
    gui.addWidgetSprite('CHILD3','default','CHERRY_SPRITE_B')

    gui.newEmpty('CHILD4')
    gui.setParent('CHILD4', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD4', 0, 1024, 1024, 1024)
    gui.addWidgetSprite('CHILD4','default','CHERRY_SPRITE_C')


    gui.newEmpty('CHILD5')
    gui.setParent('CHILD5', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD5', 1024, 1024, 1024, 1024)
    gui.addWidgetSprite('CHILD5','default','CHERRY_SPRITE_D')


    gui.newEmpty('CHILD6')
    gui.setParent('CHILD6', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD6', 2048, 1024, 1024, 1024)
    gui.addWidgetSprite('CHILD6','default','CHERRY_SPRITE_E')


    gui.newEmpty('CHILD7')
    gui.setParent('CHILD7', 'ROOT')
    --gui.addTest('CHILD')
    gui.setRect('CHILD7', 3072, 1024, 1024, 1024)
    gui.addWidgetSprite('CHILD7','default','CHERRY_SPRITE_F')

