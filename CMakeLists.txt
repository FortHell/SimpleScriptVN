cmake_minimum_required(VERSION 3.10.0)
project(Proj-VN VERSION 0.1.0 LANGUAGES C CXX)

add_executable(test core.cpp dev.cpp)

add_executable(ogl renderer.cpp helper.cpp glad/src/glad.c)

target_include_directories(ogl PRIVATE glad/include)

target_link_libraries(ogl PRIVATE glfw GL dl pthread)