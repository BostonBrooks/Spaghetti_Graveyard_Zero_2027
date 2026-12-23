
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
