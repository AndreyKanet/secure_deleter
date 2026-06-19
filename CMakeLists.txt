cmake_minimum_required(VERSION 3.10)
project(SecureDeleter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)

endif()

include_directories(include)


if(MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Zi /Od")
    set(CMAKE_EXE_LINKER_FLAGS_DEBUG "${CMAKE_EXE_LINKER_FLAGS_DEBUG} /DEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2 /MT /DNDEBUG")
else()
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fsanitize=address -g -O0")
    set(CMAKE_EXE_LINKER_FLAGS_DEBUG "${CMAKE_EXE_LINKER_FLAGS_DEBUG} -fsanitize=address")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -flto -DNDEBUG -s")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "-flto -s")
endif()

add_executable(secure_deleter
    src/main.cpp
    src/FileValidator.cpp
    src/SecureDeleter.cpp
    src/AuditLogger.cpp
    src/BatchProcessor.cpp
    src/Config.cpp
    src/FileUtils.cpp
)

if(WIN32 AND CMAKE_BUILD_TYPE STREQUAL "Release")
    set_target_properties(secure_deleter PROPERTIES LINK_FLAGS "/SUBSYSTEM:CONSOLE")
endif()


