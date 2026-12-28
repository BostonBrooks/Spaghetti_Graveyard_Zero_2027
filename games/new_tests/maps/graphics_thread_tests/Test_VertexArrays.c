#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"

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
#include "engine/common/bbCallback.h"
#include "engine/geometry/bbHeightMap.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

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


    //bbLua_dostring(lua_app.L, "graphics.newPixelBuffer('BUFFER1', 720, 480, graphics.RGBA8)");
    //bbLua_dostring(lua_app.L, "gui.addPixelBuffer('CHILD', 'BUFFER1')");

    bbLua_dostring(lua_app.L, "graphics.newPixelBuffer('BUFFER2', 720, 480, graphics.RGBA8)");
    bbLua_dostring(lua_app.L, "gui.addPixelBuffer('ROOT', 'BUFFER2')");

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

    GLuint shader_program = createProgram();

    bbVertexArray* array;
    bbHandle array_handle;

    bbAssert(!bbVertexArray_new(
        &graphics_app,//Not sure if i need this yet
        &graphics_app.vertex_arrays,
        &array,
        &array_handle,
        6,
        "VERTEX_ARRAY"));

    bbVertex vertices[] = {
        {0, 4096, 0},
        {4096,    4096, 64},
        {   0,    0, 0},
        {   0,    0, 0},
        {   4096,    4096, 64},
        {   4096, 0, 0},
    };

    glNamedBufferSubData(
        array->vbo,
        0,
        sizeof(vertices),
        vertices);

    glBindFramebuffer(GL_FRAMEBUFFER, buffer2->shared_fbo);

    glViewport(0, 0, buffer2->width, buffer2->height);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_SCISSOR_TEST);

    const GLfloat green[] = {0, 1, 0, 1};
    glClearNamedFramebufferfv(
        buffer2->shared_fbo, GL_COLOR, 0, green);

    glUseProgram(shader_program);
    glBindVertexArray(array2->vao);

    GLint buffer_size_id =
    glGetUniformLocation(shader_program, "buffer_size");
    glProgramUniform2f(shader_program, buffer_size_id, 720.0f, 480.0f);


    GLint viewport_scale_id =
    glGetUniformLocation(shader_program, "scale");
    glProgramUniform1f(shader_program, viewport_scale_id, 0.5f);



    GLint camera_sub_square_id =
    glGetUniformLocation(shader_program, "camera_sub_square");
    glProgramUniform3f(shader_program, camera_sub_square_id, 6144.0,6144.0,0);



    GLint delta_square_id =
    glGetUniformLocation(shader_program, "delta_square");
    glProgramUniform2i(shader_program, delta_square_id, 1,1);

    sfImage* image = sfImage_createFromFile("graphics/Grass.png");

    bbAssert(image != NULL);
    sfVector2u size = sfImage_getSize(image);

    GLuint texture;

    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    glTextureStorage2D(
        texture, 1, GL_RGBA8, size.x, size.y
    );

    glTextureSubImage2D(
        texture, 0,
        0, 0, size.x, size.y,
        GL_RGBA, GL_UNSIGNED_BYTE,
        sfImage_getPixelsPtr(image)
    );

    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_REPEAT);

    sfImage_destroy(image);


    glBindTextureUnit(0, texture);

    glDrawArrays(GL_TRIANGLES, 0, array2->vertex_count);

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
        bbRenderingPipelines_batchSprites(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbRenderingPipelines_renderSprites(&graphics_app);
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
