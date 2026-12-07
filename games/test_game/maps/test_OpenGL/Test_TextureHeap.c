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

    bbHandle textures[16];
    for (U32 i = 0; i < 16; i++) {
        bbTextureHeap_newTexture(heap, &textures[i], 128,128);
    }

    U8 pixels[128*128*4];
    U8 color[4];

    color[0] = UINT8_MAX;
    color[1] = 0;
    color[2] = 0;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[0],pixels);

    color[0] = 0;
    color[1] = UINT8_MAX;
    color[2] = 0;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[5],pixels);



    color[0] = 0;
    color[1] = 0;
    color[2] = UINT8_MAX;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[10],pixels);

    color[0] = UINT8_MAX;
    color[1] = UINT8_MAX;
    color[2] = 0;
    color[3] = UINT8_MAX;

    for (U32 i = 0; i < 128*128; i++) {
        pixels[i*4+0] = color[0];
        pixels[i*4+1] = color[1];
        pixels[i*4+2] = color[2];
        pixels[i*4+3] = color[3];
    }

    bbTextureHeap_uploadImage(heap,textures[15],pixels);

// draw 2 textures with 2 layers each to the screen

//    bbTextureHeap_destroy(heap);
}

int main(void) {
    test_bbTextureHeap();

    printf("all bbTextureHeap tests passed\n");

    exit(0);
}