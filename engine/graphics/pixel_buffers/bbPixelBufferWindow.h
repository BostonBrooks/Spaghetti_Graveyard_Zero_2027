#ifndef BB_PIXEL_BUFFER_WINDOW_H
#define BB_PIXEL_BUFFER_WINDOW_H

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct bbGraphics_app bbGraphics_app;



bbFlag bbPixelBuffer_initWindow(bbGraphics_app* graphics_app, bbPixelBuffer* buffer, U32 width, U32 height, char* name);


bbFlag bbPixelBuffer_resizeWindow(bbGraphics_app* graphics_app, bbPixelBuffer* buffer, U32 width, U32 height);


#endif //BB_PIXEL_BUFFER_WINDOW_H