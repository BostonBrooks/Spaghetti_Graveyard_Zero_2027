
cmake_minimum_required(VERSION 3.16)

project(Spaghetti_Graveyard_Zero_2027 LANGUAGES C)



if (CSFML3)
    add_definitions(-DBB_CSFML3=1)
endif (CSFML3)
# Use C17
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

find_package(Lua 5.4 REQUIRED)
find_package(OpenGL REQUIRED)

#enable link time optimisation
#set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)

# Locate render pass shaders
#if(WIN32)
#    file(COPY "${CMAKE_SOURCE_DIR}/engine/graphics/render_pass/shaders/"
#            DESTINATION "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/render_pass")
#else()
    file(CREATE_LINK
            "${CMAKE_SOURCE_DIR}/engine/graphics/render_pass/shaders"
            "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/render_pass"
            SYMBOLIC
    )

file(CREATE_LINK
        "${CMAKE_SOURCE_DIR}/engine/graphics/batched_rendering/shaders"
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/batched_rendering"
        SYMBOLIC
)
#endif()

# Allow includes relative to the repository root
include_directories(
        ${PROJECT_SOURCE_DIR}
        ${LUA_INCLUDE_DIR}
)

link_libraries(
        ${LUA_LIBRARIES}
        csfml-graphics
        csfml-window
        csfml-system
        csfml-network
        m
)

add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -fno-omit-frame-pointer
)

add_compile_definitions(
        _POSIX_C_SOURCE=200809L
)

add_link_options(
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(
            -O0
            -g
            -fsanitize=address,undefined
            -Werror=return-type
    )
    add_link_options(
            -fsanitize=address,undefined
    )
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(
            -O3
            -flto
    )
    add_link_options(
            -flto
    )
endif()


# Storage library
add_library(bbStorage STATIC

        engine/storage/dictionary/bbDictionary.c
        engine/storage/segmented/bbSegmentedPool.c
        engine/storage/heap/bbHeap.c
        engine/storage/segmented/bbSegmentedList_sort.c
        engine/storage/segmented/bbSegmentedList.c
        engine/storage/tree/bbTree.c

)

# Allow includes relative to the repository root
target_include_directories(bbStorage PUBLIC
        ${PROJECT_SOURCE_DIR}
)




# Lua library
add_library(bbLua STATIC



        engine/lua/bbLua_GUI.c
        engine/lua/bbLua_graphics.c
        engine/lua/bbLua_app.c


)

# Allow includes relative to the repository root
target_include_directories(bbLua  PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_LIBRARIES}
)

target_link_libraries(bbLua  PRIVATE
        bbGraphics
        bbGUI
)


# Graphics library
add_library(bbGraphics STATIC

        engine/graphics/bbGraphics_app.c
        engine/graphics/batched_rendering/bbRenderingEnvironment.c
        engine/graphics/texture_heap/bbTextureHeap.c
        engine/graphics/texture_heap/bbTextureHeap_loadImage.c
        engine/graphics/widget_sprites/bbWidgetSprite.c
        engine/graphics/textures/bbTextures.c
        engine/graphics/rendering_pipelines/bbRenderingPipeline.c
        engine/graphics/batched_rendering/bbRenderingBuffers.c
        engine/graphics/events/bbGraphicsEvent.c
        engine/graphics/rendering_pipelines/bbRenderingPipeline_resizeWindow.c
        engine/graphics/pixel_buffers/bbPixelBuffers.c
        engine/graphics/vertex_arrays/bbVertexArray.c
        engine/graphics/render_pass/HeightMap_interpolate.c
        engine/graphics/render_pass/HeightMap_shade.c
        engine/graphics/pixel_buffers/bbPixelBuffer_clear.c
        engine/graphics/render_pass/bbShader.c
        engine/graphics/render_pass/bbRenderPass.c
        engine/graphics/render_pass/ProjectVertexArray.c
        engine/graphics/render_pass/VertexArrayDepth.c
        engine/graphics/render_pass/R32F_multiply_RGBA8.c
        engine/graphics/render_pass/R32F_to_RGBA8.c
        engine/graphics/render_pass/bbPass_fog.c
        engine/graphics/world_sprites/bbWorldSprite.c

)

# Allow includes relative to the repository root
target_include_directories(bbGraphics PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_LIBRARIES}
)

target_link_libraries(bbGraphics PRIVATE
        bbStorage
        OpenGL::GL
)

############################################################
# GUI library
add_library(bbGUI STATIC

        engine/gui/bbGUI_app.c
        engine/gui/widgets/bbWidgets.c
        engine/gui/windows/bbGUI_Window.c

        engine/gui/bbScreenCoords.c
        engine/gui/drawfunctions/bbDrawFunctions.c
        engine/gui/widgets/bbWidget_addDrawFunction.c
        engine/gui/widgets/bbWidgets_draw.c
        engine/gui/events/bbGUI_Event.c
        engine/gui/windows/bbGUI_Window_resize.c

)

# Allow includes relative to the repository root
target_include_directories(bbGUI PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_LIBRARIES}
)

target_link_libraries(bbGUI PRIVATE
        bbStorage
        bbGraphics
)

###################################################


add_executable(Hello_World
        games/new_tests/maps/stand_alone_tests/Hello_World.c
)
target_link_libraries(Hello_World PRIVATE
        bbLua
        bbGUI
        bbGraphics
        bbStorage
)


###################################################


add_executable(New_Beginning
        games/new_tests/maps/graphics_thread_tests/new_beginning.c
)
target_link_libraries(New_Beginning PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(New_Beginning PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)


###################################################


add_executable(Test_Storage
        games/new_tests/maps/graphics_thread_tests/library_independence/Test_Storage.c
)
target_link_libraries(Test_Storage PRIVATE
        bbStorage
)


###################################################


add_executable(Test_Graphics
        games/new_tests/maps/graphics_thread_tests/library_independence/Test_Graphics.c
)
target_link_libraries(Test_Graphics PRIVATE
        bbGraphics
)


###################################################


add_executable(Test_GUI
        games/new_tests/maps/graphics_thread_tests/library_independence/Test_GUI.c
)
target_link_libraries(Test_GUI PRIVATE
        bbGUI
        bbGraphics
)

###################################################


add_executable(Test_VertexArrays
        games/new_tests/maps/graphics_thread_tests/Test_VertexArrays.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_VertexArrays PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_VertexArrays PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)


###################################################


add_executable(Test_Benchmark
        games/new_tests/maps/graphics_thread_tests/Test_Benchmark.c
        engine/terrain/ground_surface/bbGroundSurface.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_Benchmark PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_Benchmark PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################


add_executable(Test_PixelBuffers
        games/new_tests/maps/graphics_thread_tests/Test_PixelBuffers.c
)
target_link_libraries(Test_PixelBuffers PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_PixelBuffers PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################


add_executable(Test_Hillshading
        games/new_tests/maps/graphics_thread_tests/Test_Hillshading.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_Hillshading PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_Hillshading PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################


add_executable(Test_GroundSurface
        games/new_tests/maps/graphics_thread_tests/Test_GroundSurface.c
        engine/terrain/ground_surface/bbGroundSurface.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_GroundSurface PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_GroundSurface PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################


add_executable(Test_WidgetSpriteLayers
        games/new_tests/maps/graphics_thread_tests/Test_WidgetSpriteLayers.c
        engine/terrain/ground_surface/bbGroundSurface.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_WidgetSpriteLayers PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_WidgetSpriteLayers PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################


add_executable(Test_WorldSprites
        games/new_tests/maps/graphics_thread_tests/Test_WorldSprites.c
        engine/terrain/ground_surface/bbGroundSurface.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_WorldSprites PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_WorldSprites PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################


add_executable(Test_FixedPoint
        games/new_tests/maps/stand_alone_tests/Test_FixedPoint.c
)


###################################################



add_executable(Test_PixelBufferPipeline
        games/new_tests/maps/graphics_thread_tests/Test_PixelBufferPipeline.c
        engine/game_world/bbGameWorld_submitSprites.c
        engine/terrain/ground_surface/bbGroundSurface.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_PixelBufferPipeline PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_PixelBufferPipeline PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################


add_executable(Test_WorldTree
        games/new_tests/maps/graphics_thread_tests/Test_WorldTree.c
        engine/game_world/bbGameWorld_submitSprites.c
        engine/terrain/ground_surface/bbGroundSurface.c
        engine/geometry/bbHeightMap.c
)
target_link_libraries(Test_WorldTree PRIVATE
        bbLua
        bbGraphics
        bbStorage
        bbGUI
        OpenGL::GL
)
set_target_properties(Test_WorldTree PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)

###################################################



add_executable(Test_bbPath
        games/new_tests/maps/stand_alone_tests/Test_bbPath.c
)

###################################################
