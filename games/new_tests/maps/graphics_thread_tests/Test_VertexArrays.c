#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"
#include "engine/graphics/batched_rendering/bbRenderTarget.h"
#include "engine/gui/events/bbGUI_Event.h"
#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_graphics.h"
#include "engine/lua/bbLua_GUI.h"

#define BB_CALLBACK_IMPLEMENTATION
#include "engine/common/bbCallback.h"
#include "engine/graphics/offscreen_buffers/bbOffscreenBuffers.h"

char vertex_source[] =
"#version 460 core\n"
"layout(location = 0) in vec3 position;\n"
"uniform vec2 buffer_size;\n"
"uniform float scale;\n"
"void main() {\n"
"vec2 screenPoints = vec2(\n"
"    position.x + position.y,\n"
"    0.5 * (position.x - position.y) - position.z\n"
");\n"
"vec2 pixels = scale * screenPoints / 8.0;\n"
"vec2 ndc = 2.0 * pixels / buffer_size;\n"
"ndc.y = -ndc.y;\n"
"gl_Position = vec4(ndc, 0.0, 1.0);\n"
"}\n";

char fragment_source[] =
"#version 460 core\n"
"out vec4 fragColor;\n"
"void main() {\n"
"    fragColor = vec4(1.0, 0.0, 0.0, 1.0);\n"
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
static GLuint viewport_program;

static GLuint createProgram(void) {
    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, vertex_source);

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, fragment_source);

    viewport_program = glCreateProgram();

    glAttachShader(viewport_program, vertex);
    glAttachShader(viewport_program, fragment);

    glLinkProgram(viewport_program);

    GLint success;
    glGetProgramiv(viewport_program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetProgramInfoLog(viewport_program, sizeof(log), NULL, log);

        bbDebug( "Program linking failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return viewport_program;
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


    bbAssert(!bbWindow_new(
        &gui_app,0,
        720, 480,
        "MAIN"));

    bbGraphicsWindow_setUnimited(&graphics_app, 0);


    bbLua_doFile(lua_app.L, "lua_scripts/load_graphics.lua");
    bbLua_doFile(lua_app.L, "lua_scripts/load_VertexArrays.lua");
    bbLua_dostring(lua_app.L, "resize_widgets2(0, 720, 480)");

    bbOffscreenBuffers_init(&graphics_app.offscreen_buffers);

    //bbLua_dostring(lua_app.L, "graphics.newBuffer('BUFFER1', 512, 512)");
    //bbLua_dostring(lua_app.L, "gui.addViewport('ROOT', 'BUFFER1')");

    bbLua_dostring(lua_app.L, "graphics.newBuffer('BUFFER2', 720, 480)");
    bbLua_dostring(lua_app.L, "gui.addViewport('CHILD', 'BUFFER2')");

    bbOffscreenBuffer* buffer2;
    bbHandle buffer2_handle;

    bbDictionary_lookup(graphics_app.offscreen_buffers.dict,
        "BUFFER2", &buffer2_handle,NULL);

    bbSegmentedPool_lookup(graphics_app.offscreen_buffers.pool,
        buffer2_handle,(void**)&buffer2);

    printf("Widget successfully spawned\n");


    GLuint shader_program = createProgram();

    bbVertexArray* array;
    bbHandle array_handle;

    bbAssert(!bbVertexArray_new(
        &graphics_app,//Not sure if i need this yet
        &graphics_app.vertex_arrays,
        &array,
        &array_handle,
        24,
        "VERTEX_ARRAY"));

    bbVertex vertices[] = {
        {0, 128, 0},
        {128,    128, 0},
        {   0,    0, 0},
        {   0,    0, 0},
        {   128,    128, 0},
        {   128, 0, 0},
    };

    glNamedBufferSubData(
        array->vbo,
        0,
        sizeof(vertices),
        vertices);

    glBindFramebuffer(GL_FRAMEBUFFER, buffer2->framebuffer_id);

    glViewport(0, 0, buffer2->width, buffer2->height);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_SCISSOR_TEST);

    const GLfloat green[] = {0, 1, 0, 1};
    glClearNamedFramebufferfv(
        buffer2->framebuffer_id, GL_COLOR, 0, green);

    glUseProgram(shader_program);
    glBindVertexArray(array->vao);

    GLint buffer_size_id =
    glGetUniformLocation(shader_program, "buffer_size");
    glProgramUniform2f(shader_program, buffer_size_id, 720.0f, 480.0f);


    GLint viewport_scale_id =
    glGetUniformLocation(shader_program, "scale");
    glProgramUniform1f(shader_program, viewport_scale_id, 1.0f);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    bbProfiling_stopClock(load_time);

    while (1)
    //for (U32 i = 0; i < 100; i++)
    {
        bbGraphicsEvent event;
        while (bbGraphics_pollEvent(&graphics_app, &event) == bbSuccess)
        {
            bbGUI_handleEvent(&gui_app, &event);
        }

        bbProfiling_accumulateCounter(sprites_drawn, 10000);
        bbProfiling_startClock(draw_time);
        bbWindows_draw(&gui_app);
        bbProfiling_stopClock(draw_time);


        bbGraphicsWindows_drawViewport(&graphics_app);


        bbProfiling_startClock(batch_time);
        bbGraphicsWindows_batch(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbGraphicsWindows_render(&graphics_app);
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display_time);
        bbGraphicsWindows_display(&graphics_app);
        bbProfiling_stopClock(display_time);
    }


    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(load_time);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(batch_time);
    bbProfiling_printClock(render_time);
    bbProfiling_printClock(display_time);



}
