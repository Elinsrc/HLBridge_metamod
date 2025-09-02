cmake_minimum_required(VERSION 3.10)
project(hlbridge)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

execute_process(
    COMMAND git rev-parse --abbrev-ref HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_BRANCH
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(GIT_BRANCH)
    message(STATUS "Current Git branch: ${GIT_BRANCH}")
    add_definitions(-DGIT_BRANCH="${GIT_BRANCH}")
else()
    message(STATUS "Failed to get Git branch")
endif()

execute_process(
    COMMAND git describe --always --dirty --abbrev=7
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(GIT_COMMIT)
    message(STATUS "Current Git commit hash: ${GIT_COMMIT}")
    add_definitions(-DGIT_COMMIT="${GIT_COMMIT}")
else()
    message(STATUS "Failed to set current Git commit hash")
endif()

execute_process(
    COMMAND git rev-list --count HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_COUNT
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(GIT_COMMIT_COUNT)
    message(STATUS "Number of Git commits: ${GIT_COMMIT_COUNT}")
    add_definitions(-DGIT_COMMITS_COUNT="${GIT_COMMIT_COUNT}")
else()
    message(STATUS "Failed to get Git commit count")
endif()


include_directories(common dlls engine game_shared pm_shared public metamod)

set(SOURCES
    metamod/dllapi.cpp
    metamod/engine_api.cpp
    metamod/h_export.cpp
    metamod/meta_api.cpp)

add_library(${PROJECT_NAME}_mm SHARED ${SOURCES})

if(MSVC)
    set(CMAKE_GENERATOR_PLATFORM Win32)
    target_compile_definitions(${PROJECT_NAME}_mm PRIVATE _CRT_SECURE_NO_WARNINGS WIN32_LEAN_AND_MEAN)
    target_compile_options(${PROJECT_NAME}_mm PRIVATE /O2 /DNDEBUG /arch:IA32)
else()
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m32")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -m32")
    target_compile_definitions(${PROJECT_NAME}_mm PRIVATE linux __linux__ __USE_GNU NDEBUG)
    target_compile_options(${PROJECT_NAME}_mm PRIVATE -O3 -msse3 -flto -funroll-loops -fomit-frame-pointer -fno-stack-protector -Wno-unused-result -Wno-write-strings)
    target_link_libraries(${PROJECT_NAME}_mm PRIVATE -m32 dl)
endif()

if(WIN32)
    set_target_properties(${PROJECT_NAME}_mm PROPERTIES
        PREFIX ""
        OUTPUT_NAME "${PROJECT_NAME}_mm"
        SUFFIX ".dll"
    )
else()
    set_target_properties(${PROJECT_NAME}_mm PROPERTIES
        PREFIX ""
        OUTPUT_NAME "${PROJECT_NAME}_mm_i386"
        SUFFIX ".so"
    )
endif()
