cmake_minimum_required(VERSION 3.27)
project(crt C)

set(CMAKE_C_STANDARD 23)

# Find MPI package
find_package(MPI REQUIRED)

# Include MPI header files
include_directories(${MPI_INCLUDE_PATH})

# Create the executable
add_executable(Mpi_task main.c
        vec.h
        sphere.h)

# Link MPI libraries
target_link_libraries(Mpi_task ${MPI_LIBRARIES})
