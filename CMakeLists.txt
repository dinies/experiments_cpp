cmake_minimum_required(VERSION 3.20)
project(Cpp23Examples LANGUAGES CXX)

# Force C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 1. Grab all .cpp files in the examples/ directory
file(GLOB EXAMPLE_FILES "examples/*.cpp")

# 2. Loop through each file and create an executable
foreach(sourcefile ${EXAMPLE_FILES})
    # Get the filename without the extension (e.g., "hello_world")
    get_filename_component(name ${sourcefile} NAME_WE)
    
    # Create the executable named after the file
    add_executable(${name} ${sourcefile})
    
    # Optional: Print out which targets were created so you can see it working
    message(STATUS "Created executable: ${name}")
endforeach()
