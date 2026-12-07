cmake_minimum_required(VERSION 4.2)
project(DistributedRayTracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(DistributedRayTracer src/main.cpp
        include/rt/vec3.hpp
        include/rt/color.hpp
        include/rt/image.hpp
        src/ppm_writer.cpp
        include/rt/ppm_writer.hpp
        include/rt/ray.hpp
        include/rt/camera.hpp
        src/renderer.cpp
        include/rt/renderer.hpp
        include/rt/sphere.hpp
        include/rt/hit_record.hpp
        include/rt/hittable.hpp
        include/rt/hittable_list.hpp
        include/rt/material.hpp
)

target_include_directories(DistributedRayTracer PRIVATE include)