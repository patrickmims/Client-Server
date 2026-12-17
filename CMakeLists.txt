cmake_minimum_required(VERSION 4.3)

project(main)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
set(SRC "src")

add_definitions(-w)

find_package(json-c CONFIG)

include_directories(include)
include_directories(${PROJECT_SOURCE_DIR})

add_executable(${PROJECT_NAME} 
    ${SRC}/client/main.c
    ${SRC}/server/main.c
    #   ${SRC}/munit.c
    #   ${SRC}/queue/queue.c
    #   ${SRC}/queue/array_queue.c
)

target_link_libraries(${PROJECT_NAME}
        -lcurl
        -ljson-c
        -lmariadb
        -lpthread
        json-c::json-c)

    # try to build, server/build client/build
    # server/build: libserver.a  
    # ftp server/build/libserver.a to 'mercury'  
    

