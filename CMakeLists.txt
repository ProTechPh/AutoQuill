cmake_minimum_required(VERSION 3.20)
project(AutoQuill)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Windows subsystem
set(CMAKE_WIN32_EXECUTABLE TRUE)

# Include directories
include_directories(src)
include_directories(${CMAKE_SOURCE_DIR}/third_party)

# Source files
set(SOURCES
    src/main.cpp
    src/HotkeyHandler.cpp
    src/Clipboard.cpp
    src/OpenRouterClient.cpp
)

# Header files
set(HEADERS
    src/HotkeyHandler.hpp
    src/Clipboard.hpp
    src/OpenRouterClient.hpp
)

# Create executable
add_executable(AutoQuill ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(AutoQuill
    winhttp
    user32
    shell32
    gdi32
    ole32
)

# Set output directory
set_target_properties(AutoQuill PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Copy resources if they exist
if(EXISTS ${CMAKE_SOURCE_DIR}/resources)
    add_custom_command(TARGET AutoQuill POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:AutoQuill>/resources
    )
endif()
