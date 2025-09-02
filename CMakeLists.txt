cmake_minimum_required(VERSION 3.10)
project(hlbridge)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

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
