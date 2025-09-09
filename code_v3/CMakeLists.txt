cmake_minimum_required(VERSION 3.10)
project(RayTracing)

## Enable C++14
set(CMAKE_CXX_STANDARD 17)

# 设置CMake策略以使用GLVND库
if(POLICY CMP0072)
  cmake_policy(SET CMP0072 NEW)
endif()
# 查找OpenGL和GLUT库
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

# 包含目录
include_directories(${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})

# OpenMP
find_package(OpenMP)
if(OpenMP_CXX_FOUND)

    add_executable(RayTracing main.cpp Object.hpp Vector.cpp Vector.hpp Sphere.hpp global.hpp Triangle.hpp Scene.cpp
    Scene.hpp PointLight.hpp AreaLight.hpp BVH.cpp BVH.hpp Bounds3.hpp Ray.hpp Material.hpp Intersection.hpp
    Renderer.cpp Renderer.hpp Volume.h Photon.hpp)

    target_link_libraries(RayTracing PUBLIC OpenMP::OpenMP_CXX ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES})

    message(STATUS "OpenMP found. Compiling with OpenMP support.")

else()
    add_executable(RayTracing main.cpp Object.hpp Vector.cpp Vector.hpp Sphere.hpp global.hpp Triangle.hpp Scene.cpp
    Scene.hpp PointLight.hpp AreaLight.hpp BVH.cpp BVH.hpp Bounds3.hpp Ray.hpp Material.hpp Intersection.hpp
    Renderer.cpp Renderer.hpp Volume.h Photon.hpp)
    target_link_libraries(RayTracing PUBLIC ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES})

    message(STATUS "OpenMP not found. Compiling without OpenMP support.")

endif()

