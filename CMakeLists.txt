cmake_minimum_required(VERSION 4.0.2)

project(test_hashing)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories("include")

# Link the bcrypt library directly
add_library(bcrypt STATIC IMPORTED)
set_target_properties(bcrypt PROPERTIES IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/libbcrypt.a")

# Add only source2.cpp
add_executable(${PROJECT_NAME} "main.cpp")

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE bcrypt)