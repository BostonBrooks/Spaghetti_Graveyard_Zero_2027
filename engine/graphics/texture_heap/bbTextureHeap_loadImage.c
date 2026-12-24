#include "engine/graphics/texture_heap/bbTextureHeap_loadImage.h"

#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"


bbFlag bbTextureHeap_loadImage(
    bbTextureHeap* heap,
    bbHandle* handle,
    const char* filename)
{
    sfImage* image = sfImage_createFromFile(filename);

    bbAssert(image != NULL,
             "Failed to load image: %s\n", filename);

    sfVector2u size = sfImage_getSize(image);

    bbTextureHeap_newTexture(
        heap,
        handle,
        size.x,
        size.y);

    bbTextureHeap_uploadImage(
        heap,
        *handle,
        sfImage_getPixelsPtr(image));

    sfImage_destroy(image);

    return bbSuccess;
}
