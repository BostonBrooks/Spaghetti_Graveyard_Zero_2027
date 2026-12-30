#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"
#include "engine/graphics/compositor/R32F_to_RGBA8.h"


#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/gui/events/bbGUI_Event.h"
#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_graphics.h"
#include "engine/lua/bbLua_GUI.h"

#define BB_CALLBACK_IMPLEMENTATION
#include <float.h>

#include "engine/common/bbCallback.h"
#include "engine/geometry/bbHeightMap.h"
#include "../../../../engine/graphics/render_pass/HeightMap_interpolate.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffer_clear.h"
#include "engine/graphics/vertex_arrays/bbVertexArray_project.h"
/*
char vertex_source[] =
"#version 460 core\n"
"layout(location = 0) in vec3 position;\n"
"out vec2 texCoords;\n"
"out float depth;\n"
"uniform vec2 buffer_size;\n"
"uniform float scale;\n"
"uniform vec3 camera_sub_square;\n"
"uniform ivec2 delta_square;\n"
"void main() {\n"
"vec3 relative_position = position - camera_sub_square;\n"
"const float POINTS_PER_SQUARE = 4096.0;\n"
"relative_position.xy += vec2(delta_square) * POINTS_PER_SQUARE;\n"
"vec2 screenPoints = vec2(\n"
"    relative_position.x + relative_position.y,\n"
"    0.5 * (relative_position.x - relative_position.y) - relative_position.z\n"
");\n"
"vec2 pixels = scale * screenPoints / 8.0;\n"
"vec2 ndc = 2.0 * pixels / buffer_size;\n"
"ndc.y = -ndc.y;\n"
"gl_Position = vec4(ndc, 0.0, 1.0);\n"
"texCoords = position.xy / POINTS_PER_SQUARE;"
"depth = relative_position.y - relative_position.x;\n"
"}\n";

char fragment_source[] =
"#version 460 core\n"
"out vec4 fragColor;\n"
"in vec2 texCoords;\n"
"in float depth;\n"
"layout(binding = 0) uniform sampler2D ground_texture;\n"
//"layout(location = 1) out float fragDepth;\n"
"void main() {\n"
"    fragColor = texture(ground_texture, texCoords);\n"
"    float grey = 0.5 + depth / 8192.0;\n"
"    fragColor = vec4( grey,  grey,  grey, 1.0);\n"
//"    fragColor = vec4(fragColor.xyz * grey, 1.0);\n"
//"    fragDepth = depth;\n"
"}\n";
*/
/*
GLuint compileShader(GLenum type, const char *source) {
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetShaderInfoLog(shader, sizeof(log), NULL, log);

        bbDebug( "Shader compilation failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    return shader;
}
static GLuint pixel_buffer_program;

static GLuint createProgram(void) {
    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, vertex_source);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, fragment_source);

    pixel_buffer_program = glCreateProgram();

    glAttachShader(pixel_buffer_program, vertex);
    glAttachShader(pixel_buffer_program, fragment);

    glLinkProgram(pixel_buffer_program);

    GLint success;
    glGetProgramiv(pixel_buffer_program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetProgramInfoLog(pixel_buffer_program, sizeof(log), NULL, log);

        bbDebug( "Program linking failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return pixel_buffer_program;
}
*/

int main(void) {


    bbProfiling_newClock(load_time);
    bbProfiling_newClock(draw_time);
    bbProfiling_newClock(batch_time);
    bbProfiling_newClock(render_time);
    bbProfiling_newClock(display_time);

    bbProfiling_newCounter(sprites_drawn);

    bbProfiling_startClock(load_time);

    bbGraphics_app graphics_app;
    bbFlag flag;

    bbAssert(!bbGraphics_init(&graphics_app,
                    1024,
                    4096,
                    2));

    printf("Graphics initialised successfully\n");

    bbGUI_app gui_app;

    bbAssert(!bbGUI_init(&gui_app, &graphics_app));

    printf("GUI initialised successfully\n");

    bbLua_app lua_app;

    gui_app.on_window_resize.func = bbLuaGUI_resizeWidgets_callback;
    gui_app.on_window_resize.arg1.ptr = &lua_app;

    bbAssert(!bbLua_app_init(&lua_app, &graphics_app,&gui_app));
    bbAssert(!bbLuaGraphics_register(&lua_app));
    bbAssert(!bbLuaGUI_register(&lua_app));

    printf("Lua initialised successfully\n");


    bbAssert(!bbGUI_Window_new(
        &gui_app,0,
        720, 480,
        "MAIN"));

    bbPixelBuffer_setUnlimited(&graphics_app, 0);


    bbLua_doFile(lua_app.L, "lua_scripts/load_graphics.lua");
    bbLua_doFile(lua_app.L, "lua_scripts/load_VertexArrays.lua");
    bbLua_dostring(lua_app.L, "resize_widgets2(0, 720, 480)");


    bbLua_dostring(lua_app.L, "graphics.newPixelBuffer('BUFFER1', 720, 480, graphics.RGBA8)");
    //bbLua_dostring(lua_app.L, "gui.addPixelBuffer('CHILD', 'BUFFER1')");

    bbLua_dostring(lua_app.L, "graphics.newPixelBuffer('BUFFER2', 720, 480, graphics.RGBA8)");
    bbLua_dostring(lua_app.L, "gui.addPixelBuffer('ROOT', 'BUFFER2')");

    bbVertexArray_projection vertex_array_projection;
    bbVertexArray_depth_init(&vertex_array_projection);

    bbPixelBuffer* buffer1;
    bbHandle buffer1_handle;

    bbDictionary_lookup(graphics_app.pixel_buffers.dict,
        "BUFFER1", &buffer1_handle,NULL);

    bbSegmentedPool_lookup(graphics_app.pixel_buffers.pool,
        buffer1_handle,(void**)&buffer1);

    bbPixelBuffer* buffer2;
    bbHandle buffer2_handle;

    bbDictionary_lookup(graphics_app.pixel_buffers.dict,
        "BUFFER2", &buffer2_handle,NULL);

    bbSegmentedPool_lookup(graphics_app.pixel_buffers.pool,
        buffer2_handle,(void**)&buffer2);

    printf("Widget successfully spawned\n");

    bbHeightMap height_map;
    bbHeightMap_init(&height_map, 6, 6, "graphics/HeightMap.png");
    bbSquareCoords square_coords;
    square_coords.i = 0;
    square_coords.j = 0;
    bbHandle array_handle2;
    bbVertexArray* array2;
    bbVertexArray_newFromHeightMap(&graphics_app, &height_map,square_coords,&array2, &array_handle2);


    bbPixelBuffer* grass_buffer;


    bbPixelBuffer_newFromFile(
        &graphics_app.pixel_buffers,
        "graphics/Grass.png",
        "GRASS",
        &grass_buffer,
        NULL);

    bbPixelBuffer *float_buffer;
    bbPixelBuffer_new(&graphics_app.pixel_buffers,
        &float_buffer,NULL,720,480,GL_R32F,"GL_R32F" );

    bbPixelBuffer_clear(float_buffer, FLT_MAX, 0, 0, 0);


    bbVertexArray_project_params params;
    params.scale = 0.4;
    params.camera_sub_square.i = 6144;
    params.camera_sub_square.j = 6144;
    params.camera_sub_square.k = 0;
    params.delta_square_i = 0;
    params.delta_square_j = 1;

    bbVertexArray_projection_setParams(
        &vertex_array_projection,
        &params);

    bbVertexArray_project(
        &vertex_array_projection,
        array2,
        grass_buffer,
        float_buffer);


    bbVertexArray_projection_setDeltaSquare(
        &vertex_array_projection,
        1,
        1);

    bbVertexArray_project(
        &vertex_array_projection,
        array2,
        grass_buffer,
        float_buffer);


    bbVertexArray_projection_setDeltaSquare(
        &vertex_array_projection,
        1,
        0);

    bbVertexArray_project(
        &vertex_array_projection,
        array2,
        grass_buffer,
        float_buffer);

/*
    bbCompositor_HeightMap_to_Hillshading hillshading_compositor;
    bbCompositor_HeightMap_to_Hillshading_init(
        &hillshading_compositor,
        POINTS_PER_PIXEL,
        PIXELS_PER_TILE,
        TILES_PER_SQUARE,
        HEIGHT_MAP_PADDING
        );

    bbPixelBuffer* heightmap_buffer;
    bbPixelBuffer_newFromFile(
    &graphics_app.pixel_buffers,
    "graphics/Test_HeightMap.png",
    "ANON",
    &heightmap_buffer,
    NULL);

    bbCompose_HeightMap_to_Hillshading(
        &hillshading_compositor,
        heightmap_buffer,
        float_buffer,
        1,1);
*/
    bbPass_R32F_to_RGBA8 compositor;

    bbPass_R32F_to_RGBA8_init(
    &compositor,-8000.f, 8000.f);



    bbCompose_R32F_to_RGBA8(
    &compositor,
    float_buffer,
    buffer2);

    bbProfiling_stopClock(load_time);

    while (1)
    //for (U32 i = 0; i < 100; i++)
    {
        bbGraphicsEvent event;
        while (bbGraphics_pollEvent(&graphics_app, &event) == bbSuccess)
        {
            bbGUI_handleEvent(&gui_app, &event);
        }

        //bbProfiling_accumulateCounter(sprites_drawn, 10000);
        bbProfiling_startClock(draw_time);
        bbGUI_Windows_draw(&gui_app);
        bbProfiling_stopClock(draw_time);


        bbRenderingPipelines_drawPixelBuffers(&graphics_app);


        bbProfiling_startClock(batch_time);
        bbRenderingPipelines_batchWidgetSprites(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbRenderingPipelines_renderWidgetSprites(&graphics_app);
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display_time);
        bbPixelBuffers_displayWindow(&graphics_app);
        bbProfiling_stopClock(display_time);
    }


    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(load_time);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(batch_time);
    bbProfiling_printClock(render_time);
    bbProfiling_printClock(display_time);



}
