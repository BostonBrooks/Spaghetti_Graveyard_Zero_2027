
cmake_minimum_required(VERSION 3.16)

project(Spaghetti_Graveyard_Zero_2027 LANGUAGES C)



if (CSFML3)
    add_definitions(-DBB_CSFML3=1)
endif (CSFML3)
# Use C17
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(Lua 5.4 REQUIRED)
#enable link time optimisation
#set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)

# Allow includes relative to the repository root
include_directories(bbEngine PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_INCLUDE_DIR}
)

# Engine library
add_library(bbEngine STATIC
        engine/common/bbTerminal.c
        engine/storage/deque/bbSegmentedDeque.c
        engine/storage/deque/bbSegmentedDeque_iterator.c
        engine/storage/segmented/bbSegmentedPool3.c
        engine/storage/segmented/bbSegmentedList2.c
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
        engine/gui/bbWidgets_lua.c
)

# Allow includes relative to the repository root
target_include_directories(bbEngine PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_LIBRARIES}
)
target_link_libraries(bbEngine PRIVATE
        csfml-graphics
        csfml-window
        csfml-system
        csfml-network
)

target_compile_options(bbEngine PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        #-O3
        -g
)
target_compile_definitions(bbEngine PRIVATE
        _POSIX_C_SOURCE=200809L
)


add_library(Test_Game STATIC
        games/test_game/code/set_string.c
        games/test_game/core/instructions.c
        games/test_game/actions/actions.c

)

target_link_libraries(Test_Game PUBLIC
        bbEngine
)

# Allow includes relative to the repository root
target_include_directories(Test_Game PUBLIC
        ${PROJECT_SOURCE_DIR}
        ${LUA_LIBRARIES}
)
target_link_libraries(Test_Game PRIVATE
        csfml-graphics
        csfml-window
        csfml-system
        csfml-network
)

target_compile_options(Test_Game PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
)
target_compile_definitions(Test_Game PRIVATE
        _POSIX_C_SOURCE=200809L
)

add_executable(Hello_World
        games/test_game/maps/stand_alone_tests/Test_HelloWorld.c
)

target_link_libraries(Hello_World PRIVATE
        bbEngine
)


add_executable(Segmented_Pool
        games/test_game/maps/stand_alone_tests/Test_SegmentedPool.c
)

target_compile_definitions(Segmented_Pool PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Segmented_Pool PRIVATE
        bbEngine
)

target_compile_options(Segmented_Pool PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
)

target_link_options(Segmented_Pool PRIVATE
        -fsanitize=address,undefined
)

add_executable(Segmented_List
        games/test_game/maps/stand_alone_tests/Test_SegmentedList.c
)

target_compile_definitions(Segmented_List PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Segmented_List PRIVATE
        bbEngine
)

target_compile_options(Segmented_List PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -g
)

target_link_options(Segmented_List PRIVATE
        -fsanitize=address,undefined
)


add_executable(Segmented_Deque
        games/test_game/maps/stand_alone_tests/Test_SegmentedDeque.c
)

target_compile_definitions(Segmented_Deque PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Segmented_Deque PRIVATE
        bbEngine
)

target_compile_options(Segmented_Deque PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
)

target_link_options(Segmented_Deque PRIVATE
        -fsanitize=address,undefined
)


add_executable(Set_Time
        games/test_game/maps/stand_alone_tests/Test_setTime.c
)

target_compile_definitions(Set_Time PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Set_Time PRIVATE
        bbEngine
)

target_compile_options(Set_Time PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
)

target_link_options(Set_Time PRIVATE
        -fsanitize=address,undefined
)


add_executable(Test_Core
        games/test_game/maps/stand_alone_tests/Test_Core.c
)

target_compile_definitions(Test_Core PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Test_Core PRIVATE
        bbEngine
        Test_Game
)

target_compile_options(Test_Core PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
)

target_link_options(Test_Core PRIVATE
        -fsanitize=address,undefined
)


add_executable(Test_Deque_Iterator
        games/test_game/maps/stand_alone_tests/Test_Deque_Iterator.c
)

target_compile_definitions(Test_Deque_Iterator PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Test_Deque_Iterator PRIVATE
        bbEngine
)

target_compile_options(Test_Deque_Iterator PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
)

target_link_options(Test_Deque_Iterator PRIVATE
        -fsanitize=address,undefined
)


add_executable(Test_SortL
        games/test_game/maps/stand_alone_tests/Test_SegmentedList_sort.c
)

target_compile_definitions(Test_SortL PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Test_SortL PRIVATE
        bbEngine
)

target_compile_options(Test_SortL PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
)

target_link_options(Test_SortL PRIVATE
        -fsanitize=address,undefined
)


add_executable(Test_Actions
        games/test_game/maps/stand_alone_tests/Test_Actions.c
)

target_compile_definitions(Test_Actions PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Test_Actions PRIVATE
        bbEngine
        Test_Game
)

target_compile_options(Test_Actions PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
)

target_link_options(Test_Actions PRIVATE
        -fsanitize=address,undefined
)


add_executable(Stress_Test_Actions
        games/test_game/maps/stand_alone_tests/Stress_Test_Actions.c
)

target_compile_definitions(Stress_Test_Actions PRIVATE
        _POSIX_C_SOURCE=200809L
)

target_link_libraries(Stress_Test_Actions PRIVATE
        bbEngine
        Test_Game
)

target_compile_options(Stress_Test_Actions PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3

)

target_link_options(Stress_Test_Actions PRIVATE
        #-fsanitize=address,undefined
)


add_executable(Test_ThreadedDeque
        games/test_game/maps/stand_alone_tests/Test_ThreadedDeque.c
)
target_compile_definitions(Test_ThreadedDeque PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_ThreadedDeque PRIVATE
        bbEngine
        Test_Game
)
target_compile_options(Test_ThreadedDeque PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
)
target_link_options(Stress_Test_Actions PRIVATE
        #-fsanitize=address,undefined
)

add_executable(Test_ThreadedMacros
        games/test_game/maps/stand_alone_tests/Test_ThreadedDequeMacros.c
)
target_compile_definitions(Test_ThreadedMacros PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_ThreadedMacros PRIVATE
        bbEngine
        Test_Game
)
target_compile_options(Test_ThreadedMacros PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
)
target_link_options(Test_ThreadedMacros PRIVATE
        #-fsanitize=address,undefined
)


add_executable(Test_Tree
        games/test_game/maps/stand_alone_tests/Test_Tree.c
)
target_compile_definitions(Test_Tree PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Tree PRIVATE
        bbEngine
        Test_Game
)
target_compile_options(Test_Tree PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Tree PRIVATE
        #-fsanitize=address,undefined
)


add_executable(Test_Widgets
        games/test_game/maps/stand_alone_tests/Test_Widgets.c
)
target_compile_definitions(Test_Widgets PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Widgets PRIVATE
        bbEngine
        Test_Game
)
target_compile_options(Test_Widgets PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Widgets PRIVATE
        #-fsanitize=address,undefined
)


add_executable(Test_Dictionary
        games/test_game/maps/stand_alone_tests/Test_Dictionary.c
)
target_compile_definitions(Test_Dictionary PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Dictionary PRIVATE
        bbEngine
        Test_Game
)
target_compile_options(Test_Dictionary PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Dictionary PRIVATE
        #-fsanitize=address,undefined
)



add_executable(Test_GUI
        games/test_game/maps/stand_alone_tests/Test_GUI.c
)
target_compile_definitions(Test_GUI PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_GUI PRIVATE
        bbEngine
        Test_Game
)
target_compile_options(Test_GUI PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_GUI PRIVATE
        #-fsanitize=address,undefined
)




add_executable(Test_Lua
        games/test_game/maps/stand_alone_tests/Test_Lua.c
)
target_include_directories(Test_Lua PRIVATE ${LUA_INCLUDE_DIR})
target_compile_definitions(Test_Lua PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Lua PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
target_compile_options(Test_Lua PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Lua PRIVATE
        #-fsanitize=address,undefined
)


add_executable(Test_Lua_Init
        games/test_game/maps/test_lua/Test_Lua_Init.c
)
target_include_directories(Test_Lua_Init PRIVATE ${LUA_INCLUDE_DIR})
target_compile_definitions(Test_Lua_Init PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Lua_Init PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
target_compile_options(Test_Lua_Init PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Lua_Init PRIVATE
        #-fsanitize=address,undefined
)

add_executable(Test_Lua_Script
        games/test_game/maps/test_lua/Test_Lua_Script.c
)
target_include_directories(Test_Lua_Script PRIVATE ${LUA_INCLUDE_DIR})
target_compile_definitions(Test_Lua_Script PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Lua_Script PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
target_compile_options(Test_Lua_Script PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Lua_Script PRIVATE
        #-fsanitize=address,undefined
)

set_target_properties(Test_Lua_Script PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)


add_executable(Test_Lua_Code
        games/test_game/maps/test_lua/Test_Lua_Code.c
)
target_include_directories(Test_Lua_Code PRIVATE ${LUA_INCLUDE_DIR})
target_compile_definitions(Test_Lua_Code PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Lua_Code PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
target_compile_options(Test_Lua_Code PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Lua_Code PRIVATE
        #-fsanitize=address,undefined
)

set_target_properties(Test_Lua_Code PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)


add_executable(Test_Lua_Resize
        games/test_game/maps/test_lua/Test_Lua_Resize.c
)
target_include_directories(Test_Lua_Resize PRIVATE ${LUA_INCLUDE_DIR})
target_compile_definitions(Test_Lua_Resize PRIVATE
        _POSIX_C_SOURCE=200809L
)
target_link_libraries(Test_Lua_Resize PRIVATE
        bbEngine
        Test_Game
        ${LUA_LIBRARIES}
)
target_compile_options(Test_Lua_Resize PRIVATE
        #-fsanitize=address,undefined
        -fno-omit-frame-pointer
        -O3
        -g
)
target_link_options(Test_Lua_Resize PRIVATE
        #-fsanitize=address,undefined
)

set_target_properties(Test_Lua_Resize PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
        "${CMAKE_SOURCE_DIR}/games/test_game/maps/test_lua"
)