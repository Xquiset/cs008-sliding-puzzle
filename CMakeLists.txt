cmake_minimum_required(VERSION 3.10)
project(sliding_puzzle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        malena
        GIT_REPOSITORY https://github.com/daversmith/Malena.git
        GIT_TAG master
)

set(MALENA_ENABLE_SCREENSHARE OFF CACHE BOOL "" FORCE)
set(MALENA_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(malena)

add_executable(sliding_puzzle main.cpp
        src/AppManifest.h
        src/App.h
        src/objects/FileSystem.cpp
        src/objects/FileSystem.h
        src/objects/Graph.h
        src/objects/Graph.cpp
        src/components/Header.cpp
        src/components/Card.cpp
        src/scenes/MenuScene.h
        src/components/PuzzlePiece.cpp
        src/components/PuzzlePiece.h
        src/components/PuzzleGrid.h
        src/utils/Positioning.h
        src/components/Sidebar.cpp
        src/components/Sidebar.h
        src/utils/GameLogic.h)


add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
        COMMENT "Copying assets directory to the build output folder..."
)

target_link_libraries(${PROJECT_NAME} PRIVATE Malena::Malena)
