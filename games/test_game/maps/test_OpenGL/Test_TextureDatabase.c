
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include "engine/graphics/textures/bbTextures.h"

void test_database(void) {
    /////////////////////////////////////////////
    printf("Initialising the database\n");

    bbTextureHeap* heap;
    bbTextureHeap_new(&heap, 128, 512, 2);

    bbTextures parent;
    bbTextures child;

    bbTextures_init(&parent, NULL, heap, "graphics");
    bbTextures_init(&child, &parent, heap, "graphics");

    /////////////////////////////////////////////
    printf("Registering the textures\n");

    bbTexture_register(&parent, "RED", "red.png");
    bbTexture_register(&parent, "RED_ALIAS", "red.png");

    bbTexture_register(&child, "BLUE", "blue.png");

    /////////////////////////////////////////////
    printf("Testing lookup without acquisition\n");

    bbTexture_ref ref;

    bbFlag flag = bbTexture_getRef(&child, &ref, "RED");

    bbAssert(flag == bbSuccess, "Lookup failed\n");
    bbAssert(ref.owner == &parent, "Incorrect owner\n");
    bbAssert(ref.texture->reference_count == 0,
         "Unexpected reference count\n");
}

int main(void) {
    test_database();

    printf("All texture database tests passed\n");
}