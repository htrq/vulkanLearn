cmake_minimum_required(VERSION 3.10)

project(learn2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

# Исходные файлы
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/VulkanRenderer.cpp
)

# Подключаем GLM (header-only)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include/*
    # GLM (если установлен в системе, можно просто `find_package(glm)`)
    /home/htrq/GLM/glm-master
)

# Ищем Vulkan и подключаем
find_package(Vulkan REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Vulkan::Vulkan)

# Ищем GLFW и подключаем
find_package(glfw3 REQUIRED)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${GLFW_INCLUDE_DIRS}
)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)

# Доп. флаги компиляции
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
