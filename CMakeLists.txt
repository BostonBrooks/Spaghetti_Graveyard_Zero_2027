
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
        engine/gui/bbLuaGui.c
        engine/gui/bbGUI_registerLua.c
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
        engine/graphics/lua/bbLuaGraphics.c
        engine/gui/bbWidget_addDrawFunction.c
        engine/gui/batched_rendering/bbRenderingBuffers.c
        engine/gui/batched_rendering/bbRenderingEnvironment.c
        engine/gui/draw_functions/bbDrawFunction_batched.c
        engine/graphics/windows/bbGraphicsWindow.c
)

# Allow includes relative to the repository root
target_include_directories(bbEngine PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_LIBRARIES}
)


###################################################

add_library(Test_Game STATIC
        games/test_game/code/set_string.c
        games/test_game/core/instructions.c
        games/test_game/actions/actions.c

)
target_link_libraries(Test_Game PUBLIC
        bbEngine
)

###################################################


add_executable(Hello_World
        games/test_game/maps/stand_alone_tests/Test_HelloWorld.c
)
target_link_libraries(Hello_World PRIVATE
        bbEngine
)


###################################################


add_executable(Segmented_Pool
        games/test_game/maps/stand_alone_tests/Test_SegmentedPool.c
)
target_link_libraries(Segmented_Pool PRIVATE
        bbEngine
)

###################################################

add_executable(Segmented_List
        games/test_game/maps/stand_alone_tests/Test_SegmentedList.c
)
target_link_libraries(Segmented_List PRIVATE
        bbEngine
)
###################################################

add_executable(Segmented_Deque
        games/test_game/maps/stand_alone_tests/Test_SegmentedDeque.c
)
target_link_libraries(Segmented_Deque PRIVATE
        bbEngine
)


###################################################

add_executable(Set_Time
        games/test_game/maps/stand_alone_tests/Test_setTime.c
)
target_link_libraries(Set_Time PRIVATE
        bbEngine
)


###################################################

add_executable(Test_Core
        games/test_game/maps/stand_alone_tests/Test_Core.c
)
target_link_libraries(Test_Core PRIVATE
        bbEngine
        Test_Game
)


###################################################


add_executable(Test_Deque_Iterator
        games/test_game/maps/stand_alone_tests/Test_Deque_Iterator.c
)
target_link_libraries(Test_Deque_Iterator PRIVATE
        bbEngine
)

###################################################

add_executable(Test_SortL
        games/test_game/maps/stand_alone_tests/Test_SegmentedList_sort.c
)
target_link_libraries(Test_SortL PRIVATE
        bbEngine
)

###################################################

add_executable(Test_Actions
        games/test_game/maps/stand_alone_tests/Test_Actions.c
)
target_link_libraries(Test_Actions PRIVATE
        bbEngine
        Test_Game
)




###################################################

add_executable(Stress_Test_Actions
        games/test_game/maps/stand_alone_tests/Stress_Test_Actions.c
)
target_link_libraries(Stress_Test_Actions PRIVATE
        bbEngine
        Test_Game
)


###################################################

add_executable(Test_ThreadedDeque
        games/test_game/maps/stand_alone_tests/Test_ThreadedDeque.c
)
target_link_libraries(Test_ThreadedDeque PRIVATE
        bbEngine
        Test_Game
)


###################################################

add_executable(Test_ThreadedMacros
        games/test_game/maps/stand_alone_tests/Test_ThreadedDequeMacros.c
)
target_link_libraries(Test_ThreadedMacros PRIVATE
        bbEngine
        Test_Game
)


###################################################

add_executable(Test_Tree
        games/test_game/maps/stand_alone_tests/Test_Tree.c
)
target_link_libraries(Test_Tree PRIVATE
        bbEngine
        Test_Game
)


###################################################


add_executable(Test_Widgets
        games/test_game/maps/stand_alone_tests/Test_Widgets.c
)
target_link_libraries(Test_Widgets PRIVATE
        bbEngine
        Test_Game
)

###################################################

add_executable(Test_Dictionary
        games/test_game/maps/stand_alone_tests/Test_Dictionary.c
)
target_link_libraries(Test_Dictionary PRIVATE
        bbEngine
        Test_Game
)



###################################################

add_executable(Test_GUI
        games/test_game/maps/stand_alone_tests/Test_GUI.c
)
target_link_libraries(Test_GUI PRIVATE
        bbEngine
        Test_Game
)


###################################################


add_executable(Test_Lua
        games/test_game/maps/stand_alone_tests/Test_Lua.c
)
target_link_libraries(Test_Lua PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)

###################################################

add_executable(Test_Lua_Init
        games/test_game/maps/test_lua/Test_Lua_Init.c
)

target_link_libraries(Test_Lua_Init PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)



###################################################


add_executable(Test_Lua_Script
        games/test_game/maps/test_lua/Test_Lua_Script.c
)
target_link_libraries(Test_Lua_Script PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
set_target_properties(Test_Lua_Script PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)


#####################################################

add_executable(Test_Lua_Code
        games/test_game/maps/test_lua/Test_Lua_Code.c
)
target_link_libraries(Test_Lua_Code PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
set_target_properties(Test_Lua_Code PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)


###################################################

add_executable(Test_Lua_Resize
        games/test_game/maps/test_lua/Test_Lua_Resize.c
)
target_compile_definitions(Test_Lua_Resize PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Lua_Resize PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
set_target_properties(Test_Lua_Resize PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)

###################################################

add_executable(Test_Lua_MultiWindow
        games/test_game/maps/test_lua/Test_Lua_MultiWindow.c
)
target_link_libraries(Test_Lua_MultiWindow PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_Lua_MultiWindow PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)

###################################################

add_executable(Test_Textures
        games/test_game/maps/test_lua/Test_Textures.c
)
target_link_libraries(Test_Textures PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
set_target_properties(Test_Textures PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)


###################################################

add_executable(Test_Set
        games/test_game/maps/stand_alone_tests/Test_Set.c
        engine/storage/set/bbSet.c
)


###################################################

add_executable(Test_OpenGL
        games/test_game/maps/test_OpenGL/Test_OpenGL.c
)

target_link_libraries(Test_OpenGL PRIVATE OpenGL::GL)
set_target_properties(Test_OpenGL PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_OpenGL"
)

###################################################

add_executable(Test_Serialise_bbAction
        games/test_game/maps/stand_alone_tests/Test_Serialise_bbAction.c
)
target_link_libraries(Test_Serialise_bbAction PUBLIC
        bbEngine
        Test_Game
)


###################################################

add_executable(Test_Replay
        games/test_game/maps/stand_alone_tests/Test_Replay.c
)
target_link_libraries(Test_Replay PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)

###################################################

add_executable(Test_Heap
        games/test_game/maps/stand_alone_tests/Test_Heap.c
        engine/storage/heap/bbHeap.c
)

###################################################


add_executable(Test_TextureHeap
        games/test_game/maps/test_OpenGL/Test_TextureHeap.c
        engine/graphics/texture_heap/bbTextureHeap.c
        engine/storage/heap/bbHeap.c
        engine/storage/segmented/bbSegmentedPool.c
)

target_link_libraries(Test_TextureHeap PRIVATE OpenGL::GL)
set_target_properties(Test_TextureHeap PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_OpenGL"
)

###################################################


add_executable(Test_TextureDatabase
        games/test_game/maps/test_OpenGL/Test_TextureDatabase.c
        engine/graphics/textures/bbTextures.c
        engine/graphics/texture_heap/bbTextureHeap.c
        engine/storage/heap/bbHeap.c
        engine/storage/segmented/bbSegmentedPool.c
        engine/storage/dictionary/bbDictionary.c
        engine/graphics/texture_heap/bbTextureHeap_loadImage.c
)

target_link_libraries(Test_TextureDatabase PRIVATE OpenGL::GL)
set_target_properties(Test_TextureDatabase PROPERTIES
RUNTIME_OUTPUT_DIRECTORY
"${CMAKE_SOURCE_DIR}/games/test_game/maps/test_OpenGL"
)

###################################################


add_executable(Test_WidgetSprites
        games/test_game/maps/test_OpenGL/Test_WidgetSprites.c
        engine/graphics/textures/bbTextures.c
        engine/graphics/texture_heap/bbTextureHeap.c
        engine/storage/heap/bbHeap.c
        engine/storage/segmented/bbSegmentedPool.c
        engine/storage/dictionary/bbDictionary.c
        engine/graphics/texture_heap/bbTextureHeap_loadImage.c
        engine/graphics/sprites/bbWidgetSprite.c
)

target_link_libraries(Test_WidgetSprites PRIVATE OpenGL::GL)
set_target_properties(Test_WidgetSprites PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_OpenGL"
)

###########################################################

add_executable(Test_Lua_OpenGL
        games/test_game/maps/combined_tests/Test_Lua_OpenGL.c
)
target_link_libraries(Test_Lua_OpenGL PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_Lua_OpenGL PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)

###################################################

add_executable(Test_Lua_bbGraphics
        games/test_game/maps/combined_tests/Test_Lua_bbGraphics.c
)
target_link_libraries(Test_Lua_bbGraphics PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_Lua_bbGraphics PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)

###################################################


add_executable(Test_bbLuaGraphics
        games/test_game/maps/combined_tests/Test_bbLuaGraphics.c
)
target_link_libraries(Test_bbLuaGraphics PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_bbLuaGraphics PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)

###################################################


add_executable(Test_VAR_ARGS
        games/test_game/maps/stand_alone_tests/Test_VAR_ARGS.c
)
target_link_libraries(Test_VAR_ARGS PRIVATE
        bbEngine
)

###################################################




add_executable(Test_bbFlag
        games/test_game/maps/stand_alone_tests/Test_bbFlag.c
)

###################################################



add_executable(Test_DynamicArray
        games/test_game/maps/stand_alone_tests/Test_DynamicArray.c
)

###################################################


add_executable(Test_loadFromScript
        games/test_game/maps/combined_tests/Test_loadFromScript.c
)
target_link_libraries(Test_loadFromScript PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_loadFromScript PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)




###################################################


add_executable(Test_bbProfiling
        games/test_game/maps/stand_alone_tests/Test_bbProfiling.c
)

###################################################

add_executable(Test_manySprites
        games/test_game/maps/combined_tests/Test_manySprites.c
)
target_link_libraries(Test_manySprites PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_manySprites PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)

###################################################

add_executable(Test_batchedRendering
        games/test_game/maps/combined_tests/Test_batchedRendering.c
)
target_link_libraries(Test_batchedRendering PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_batchedRendering PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)

###################################################

add_executable(Test_manyWidgets
        games/test_game/maps/combined_tests/Test_manyWidgets.c
)
target_link_libraries(Test_manyWidgets PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_manyWidgets PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)


###################################################

add_executable(Test_batchedWindows
        games/test_game/maps/combined_tests/Test_batchedWindows.c
)
target_link_libraries(Test_batchedWindows PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
        OpenGL::GL
)
set_target_properties(Test_batchedWindows PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/combined_tests"
)

###################################################



add_executable(Test_multiContext
        games/test_game/maps/stand_alone_tests/Test_multiContext.c
)
target_link_libraries(Test_multiContext PRIVATE
        OpenGL::GL
)

###################################################
