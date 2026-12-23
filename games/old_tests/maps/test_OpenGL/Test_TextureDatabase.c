
#include <stdio.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include "engine/graphics/textures/bbTextures.h"

void test_database(void) {

    printf("Initialising OpenGL\n");
    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;

    sfVideoMode mode;
    mode.height = 480;
    mode.width = 640;
    mode.bitsPerPixel = 32;
    sfRenderWindow *window = sfRenderWindow_create(mode, "lets learn opengl", sfResize | sfClose, &settings);

    GLint profile;
    glGetIntegerv(GL_CONTEXT_PROFILE_MASK, &profile);

    bbAssert(
        profile & GL_CONTEXT_COMPATIBILITY_PROFILE_BIT,
        "Expected compatibility profile\n");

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

    /////////////////////////////////////////////
    printf("Testing acquisition and deduplication\n");

    bbTexture_ref red;
    bbTexture_ref alias;
    bbTexture_ref blue;

    bbTexture_acquire(&child, "RED", &red);
    bbTexture_acquire(&child, "RED_ALIAS", &alias);
    bbTexture_acquire(&child, "BLUE", &blue);

    bbAssert(red.texture == alias.texture,
             "Filename deduplication failed\n");

    bbAssert(red.texture->reference_count == 2,
             "Incorrect reference count\n");

    bbAssert(blue.texture->reference_count == 1,
             "Incorrect reference count\n");

    bbTextureRect red_rect;
    bbTextureRect blue_rect;

    bbTexture_getRect(&red, &red_rect);
    bbTexture_getRect(&blue, &blue_rect);


    /////////////////////////////////////////////
    printf("Testing release\n");

    bbTexture_release(&alias);

    bbAssert(red.texture->reference_count == 1,
             "Incorrect reference count\n");

    bbTexture* texture = red.texture;

    bbTexture_release(&red);

    bbAssert(texture->reference_count == 0,
             "Texture still acquired\n");

    bbAssert(texture->texture_heap_handle.u64 == 0,
    "Heap handle not cleared\n");

    /////////////////////////////////////////////
    printf("Testing reacquisition\n");

    bbTexture_acquire(&child, "RED", &red);

    bbAssert(red.texture == texture,
             "Resource identity changed\n");

    bbAssert(red.texture->reference_count == 1,
             "Reacquisition failed\n");

    bbTexture_getRect(&red, &red_rect);


    /////////////////////////////////////////////
    printf("Cleanup\n");

    bbTexture_release(&red);
    bbTexture_release(&blue);

    bbTextures_destroy(&child);
    bbTextures_destroy(&parent);

    bbTextureHeap_destroy(heap);
}

int main(void) {
    test_database();

    printf("All texture database tests passed\n");
}