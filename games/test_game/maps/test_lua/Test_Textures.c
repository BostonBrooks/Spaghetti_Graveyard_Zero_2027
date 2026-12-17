#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/textures/bbTextures.h"

int main(void) {
    bbTextures textures;

    bbTextures_init(&textures, NULL,"graphics");

    bbTexture_register(&textures,
                       "CHERRY_BLOSOM",
                       "CherryBlossom.png",
                          true);

    bbTexture_register(&textures,
                       "CHERRY_BLOSOM2",
                       "CherryBlossom.png",
                          true);

    bbTexture_acquire(&textures, "CHERRY_BLOSOM");
    bbTexture_acquire(&textures, "CHERRY_BLOSOM2");

    sfTexture *texture, *texture2;

    bbTexture_get(&textures, &texture,"CHERRY_BLOSOM");
    bbTexture_get(&textures, &texture2, "CHERRY_BLOSOM2");

    bbAssert(texture == texture2, "Should share the same texture\n");

    bbTexture_release(&textures, "CHERRY_BLOSOM");
    bbTexture_release(&textures, "CHERRY_BLOSOM2");
bbHere();
    bbTexture_get(&textures, &texture,"CHERRY_BLOSOM");


}
