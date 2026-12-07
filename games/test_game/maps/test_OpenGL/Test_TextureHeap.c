#include <stdio.h>
#include <stdlib.h>

#include "engine/graphics/texture_heap/bbTextureHeap.h"

static void test_bbTextureHeap(void) {

    sfVideoMode mode;
    mode.height = 480;
    mode.width = 640;
    mode.bitsPerPixel = 32;
    sfRenderWindow *window = sfRenderWindow_create(mode, "lets learn opengl", sfResize | sfClose, NULL);

    bbTextureHeap* heap;
    bbTextureHeap_new(&heap, 128, 512, 2);

    bbHandle textures[17];
    for (U32 i = 0; i < 17; i++) {
        bbTextureHeap_newTexture(heap, &textures[i], 128,128);
    }


//    bbTextureHeap_destroy(heap);
}

int main(void) {
    test_bbTextureHeap();

    printf("all bbTextureHeap tests passed\n");

    exit(0);
}