cmake_minimum_required(VERSION 4.2)
project(DistributedRayTracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_library(rt_core STATIC
        include/rt/Vec3.hpp
        include/rt/color.hpp
        include/rt/image.hpp
        include/rt/ray.hpp
        include/rt/camera.hpp
        include/rt/sphere.hpp
        include/rt/hit_record.hpp
        include/rt/hittable.hpp
        include/rt/hittable_list.hpp
        include/rt/material.hpp
        src/renderer.cpp
        src/ppm_writer.cpp
        include/rt/ppm_writer.hpp
        include/rt/renderer.hpp
)

target_include_directories(rt_core PUBLIC include)

add_executable(DistributedRayTracer src/main.cpp
        include/rt/render_settings.hpp
        include/rt/scene.hpp
        include/rt/directional_light.hpp
)

add_executable(rt_tests
        tests/test_vec3.cpp
        tests/test_image.cpp
        tests/test_ray.cpp
        tests/test_camera.cpp
        tests/test_sphere.cpp
        tests/test_hittable_list.cpp
        tests/test_renderer.cpp
        tests/test_material.cpp
        tests/test_render_settings.cpp
        tests/test_directional_light.cpp
)

target_link_libraries(DistributedRayTracer PRIVATE rt_core)
target_link_libraries(rt_tests PRIVATE
        rt_core
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(rt_tests)