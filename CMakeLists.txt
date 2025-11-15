cmake_minimum_required(VERSION 3.20)
project(hatch_generator)

# 1) C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 5) Графика выключена по умолчанию
option(WITH_GRAPHICS "Build with graphical frontend" OFF)

# 2) Компиляция проекта
set(SOURCES
    main.cpp
    backend/pipeline/simplepipeline.cpp
)

include_directories(.
    backend
    backend/pipeline
)

# Обработка графики
if(WITH_GRAPHICS)
    find_package(OpenGL REQUIRED)
    find_package(GLUT REQUIRED)
    
    list(APPEND SOURCES frontend/render.cpp)
    include_directories(frontend)
    add_compile_definitions(WITH_GRAPHICS)
endif()

# 3) Создание исполняемого файла
add_executable(hatch_generator ${SOURCES})

if(WITH_GRAPHICS)
    target_link_libraries(hatch_generator GL GLU glut)
endif()

# 4) Doxygen
find_package(Doxygen)
if(DOXYGEN_FOUND)
    doxygen_add_docs(docs ${CMAKE_CURRENT_SOURCE_DIR})
endif()