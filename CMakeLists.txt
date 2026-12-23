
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
# Engine library
add_library(bbEngine STATIC
        engine/storage/deque/bbSegmentedDeque.c
        engine/storage/deque/bbSegmentedDeque_iterator.c
        engine/storage/segmented/bbSegmentedPool.c
        engine/storage/segmented/bbSegmentedList.c
        engine/storage/segmented/bbSegmentedList_sort.c
        engine/core/bbCore.c
        engine/core/bbInstruction.c
        engine/core/bbCore_integrity.c
        engine/core/bbInstruction_internal.c
        engine/actions/bbAction_instructions.c
        engine/actions/bbAction.c
        engine/profiling/bbProfiling.c
        engine/storage/threadsafe_deque/bbThreadedDeque.c
        engine/storage/tree/bbTree.c
        engine/gui/bbWidgets.c
        engine/gui/bbWidgets_draw.c
        engine/storage/dictionary/bbDictionary.c
        engine/gui/bbGUI.c
        engine/gui/bbScreenCoords.c
        engine/gui/bbWindow.c
        engine/storage/set/bbSet.c
        engine/actions/bbAction_serialise.c
        engine/serialisation/bbFile.c
        engine/gui/bbDrawFunctions.c
        engine/gui/draw_functions/bbDrawFunction_unbatched.c
        engine/graphics/sprites/bbWidgetSprite.c
        engine/graphics/textures/bbTextures.c
        engine/graphics/texture_heap/bbTextureHeap.c
        engine/storage/heap/bbHeap.c
        engine/graphics/texture_heap/bbTextureHeap_loadImage.c
        engine/graphics/bbGraphics.c
        engine/gui/bbWidget_addDrawFunction.c
        engine/gui/batched_rendering/bbRenderingBuffers.c
        engine/gui/batched_rendering/bbRenderingEnvironment.c
        engine/gui/draw_functions/bbDrawFunction_batched.c
        engine/graphics/windows/bbGraphicsWindow.c
        engine/lua/bbLua_GUI.c
        engine/lua/bbLua_graphics.c
        engine/lua/bbLua_app.c
)

# Allow includes relative to the repository root
target_include_directories(bbEngine PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_LIBRARIES}
)


###################################################


add_executable(Hello_World
        games/new_tests/maps/stand_alone_tests/Hello_World.c
)
target_link_libraries(Hello_World PRIVATE
        bbEngine
)


###################################################


add_executable(New_Beginning
        games/new_tests/maps/graphics_thread_tests/new_beginning.c
)
target_link_libraries(New_Beginning PRIVATE
        bbEngine
        OpenGL::GL
)
set_target_properties(New_Beginning PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/new_tests/maps/graphics_thread_tests/"
)