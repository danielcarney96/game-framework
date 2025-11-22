cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 23)

project(app VERSION 1.0.0)

find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)

file(GLOB_RECURSE ENGINE_SOURCES engine/*.cpp)
file(GLOB_RECURSE GAME_SOURCES game/*.cpp)

add_executable(app main.cpp ${ENGINE_SOURCES} ${GAME_SOURCES})

set(SDL2
  /Library/Frameworks/SDL2.framework)
set(SDL2_image
  /Library/Frameworks/SDL2_image.framework)
set(SDL2_ttf
  /Library/Frameworks/SDL2_ttf.framework)

target_link_libraries(
    app PRIVATE
    ${SDL2}/Versions/A/SDL2
    ${SDL2_image}/Versions/A/SDL2_image
    ${SDL2_ttf}/Versions/A/SDL2_ttf
)

target_include_directories(
    app PRIVATE
    ${SDL2}/Versions/A/Headers
    ${SDL2_image}/Versions/A/Headers
    ${SDL2_ttf}/Versions/A/Headers
    engine
    game
)
