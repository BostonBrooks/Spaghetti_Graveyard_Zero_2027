#ifndef BB_LOAD_IMAGE_H
#define BB_LOAD_IMAGE_H


#include "bbTextureHeap.h"

bbFlag bbTextureHeap_loadImage(
    bbTextureHeap* heap,
    bbHandle* handle,
    const char* filename);

#endif
