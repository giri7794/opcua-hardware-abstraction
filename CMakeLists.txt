cmake_minimum_required(VERSION 3.16)
project(MyADCProject LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 99)

# Add open62541 library
add_library(open62541 STATIC
    open62541/open62541.c
)

target_include_directories(open62541 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/open62541
)

# Server executable
add_executable(opcua_server
    src/server.cpp
    src/adc.cpp
)

target_include_directories(opcua_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(opcua_server PRIVATE
    open62541
    ws2_32
    iphlpapi
)

# Client executable
add_executable(opcua_client
    src/client.cpp
)

target_include_directories(opcua_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(opcua_client PRIVATE
    open62541
    ws2_32
    iphlpapi
)

# Enable threading support
find_package(Threads REQUIRED)
target_link_libraries(opcua_server PRIVATE Threads::Threads)
target_link_libraries(opcua_client PRIVATE Threads::Threads)

# Ensure Windows-specific definitions
if(WIN32)
    target_compile_definitions(open62541 PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()