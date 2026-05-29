cmake_minimum_required(VERSION 3.15)
project(SlapBall)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

file(GLOB SOURCES "src/*.cpp")

add_executable(SlapBall ${SOURCES})
target_link_libraries(SlapBall raylib)
target_include_directories(SlapBall PRIVATE src)

if(APPLE)
    target_link_libraries(SlapBall "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()

# Copiar assets si existen
if(EXISTS "${CMAKE_SOURCE_DIR}/assets")
    add_custom_command(TARGET SlapBall POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:SlapBall>/assets")
endif()
