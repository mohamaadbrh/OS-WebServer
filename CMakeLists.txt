cmake_minimum_required(VERSION 3.15)

project(OS_WebServer C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(test_queue test_queue.c
        queue.c
        queue.h)

add_executable(test_cache test_cache.c
        cache.c
        cache.h)

add_executable(test_http test_http.c
        http.c
        http.h)

add_executable(test_file test_file.c file.c file.h cache.c
        cache.h)

add_executable(test_special test_special.c special.c special.h)
if(UNIX)
    add_executable(test_server
            test_server.c
            server.c
            server.h)
endif()
if(UNIX)
    find_package(Threads REQUIRED)

    add_executable(test_pool
            test_pool.c
            pool.c
            pool.h
            queue.c
            queue.h)

    target_link_libraries(test_pool Threads::Threads)
endif()
if(UNIX)
    add_executable(test_pool_sff
            test_pool_sff.c
            pool.c
            pool.h
            queue.c
            queue.h)

    target_link_libraries(test_pool_sff Threads::Threads)
endif()
if(UNIX)
    find_package(Threads REQUIRED)

    add_executable(wserver
            main.c
            queue.c
            queue.h
            cache.c
            cache.h
            http.c
            http.h
            file.c
            file.h
            special.c
            special.h
            server.c
            server.h
            pool.c
            pool.h)

    target_link_libraries(wserver Threads::Threads)
endif()