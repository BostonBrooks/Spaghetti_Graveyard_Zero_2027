#ifndef BB_HEIGHTMAP_INTERPOLATE_H
#define BB_HEIGHTMAP_INTERPOLATE_H
#include "engine/common/bbIntTypes.h"

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct {

    GLuint shader_program;


    GLuint points_per_pixel_location;
    GLuint pixels_per_tile_location;
    GLuint tiles_per_square_location;
    GLuint height_map_padding_location;
    GLuint L_Kernel_location;
    GLuint GD_Kernel_location;
    GLuint square_coords_location;
    GLuint buffer_size_location;

    GLuint vao;
    GLuint vbo;

} bbCompositor_HeightMap_interpolate;

bbFlag bbCompositor_interpolate_init(
    bbCompositor_HeightMap_interpolate *compositor,
    U32 points_per_pixel,
    U32 pixels_per_tile,
    U32 tiles_per_square,
    U32 height_map_padding);

bbFlag bbCompose_HeightMap_interpolate(
    bbCompositor_HeightMap_interpolate *compositor,
    bbPixelBuffer* height_map,
    bbPixelBuffer* interpolated,
    I32 square_i,
    I32 square_j);

#endif //BB_HEIGHTMAP_INTERPOLATE_H