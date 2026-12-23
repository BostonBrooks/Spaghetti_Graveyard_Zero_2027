
#include <stdio.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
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
    printf("Initialising Widget Sprites\n");

    bbWidgetSprites child_sprites, parent_sprites;

    bbWidgetSprites_init(&parent_sprites, NULL, &parent);
    bbWidgetSprites_init(&child_sprites, &parent_sprites, &child);

    bbAssert(child_sprites.pool == parent_sprites.pool,
        "Shared pool not shared\n");

    bbWidgetSprite_register(
    &parent_sprites, "RED_SPRITE", "RED",
    0, 0, 16, 16,
    0, 0, 32, 32);

    bbWidgetSprite_register(
        &child_sprites, "BLUE_SPRITE", "BLUE",
        0, 0, 16, 16,
        0, 0, 32, 32);


    /////////////////////////////////////////////
    printf("Testing inherited lookup\n");

    bbWidgetSprite_ref sprite_ref;

     flag = bbWidgetSprite_getRef(
        &child_sprites, &sprite_ref, "RED_SPRITE");

    bbAssert(flag == bbSuccess, "Sprite lookup failed\n");

    bbAssert(sprite_ref.owner == &parent_sprites,
        "Incorrect sprite owner\n");

    bbAssert(sprite_ref.sprite != NULL,
        "Invalid sprite pointer\n");

    bbAssert(sprite_ref.sprite->draw_width == 32,
        "Incorrect sprite width\n");


    /////////////////////////////////////////////
    printf("Testing rect resolution\n");
    bbTextureRect rect;

    flag = bbWidgetSprite_getRect(&sprite_ref, &rect);

    bbAssert(flag == bbSuccess, "getRect failed\n");

    bbAssert(rect.texture_right - rect.texture_left == 32,
        "Incorrect rectangle width\n");

    bbAssert(rect.texture_bottom - rect.texture_top == 32,
        "Incorrect rectangle height\n");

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

    printf("All sprite database tests passed\n");
}