cmake_minimum_required(VERSION 4.4)

project(magma LANGUAGES CXX)

include(GNUInstallDirs)
include(CTest)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(magma
    src/window.cpp
    src/glfw_context.cpp
)
add_library(magma::magma ALIAS magma)

target_compile_features(magma PUBLIC cxx_std_26)

target_include_directories(magma
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(BUILD_TESTING)
    add_subdirectory(test)
endif()

install(TARGETS magma
    EXPORT magma_targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT magma_targets
    FILE magma-targets.cmake
    NAMESPACE magma::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/magma
)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

target_link_libraries(magma
    PUBLIC
        OpenGL::GL
        GLEW::GLEW
    PRIVATE
        glfw
)