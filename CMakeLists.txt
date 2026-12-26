cmake_minimum_required(VERSION 3.28)
project(bigmath LANGUAGES CXX VERSION 1.0.0)

include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${CMAKE_CXX_IMPLICIT_INCLUDE_DIRECTORIES})

find_package(cpp-core-utils CONFIG REQUIRED)

set(EXAMPLES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/examples)
set(HEADERS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/bmath)

option(BIGMATH_BUILD_EXAMPLES "Build examples" ON)

set(BIGMATH_INCLUDE_NAME "bmath" CACHE STRING "Subdirectory name for installed headers")
set(BIGMATH_CUSTOM_INSTALL_DIR "" CACHE PATH "Optional custom directory to directly copy header files during install")

file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/include)
if(NOT EXISTS ${CMAKE_CURRENT_BINARY_DIR}/include/${BIGMATH_INCLUDE_NAME})
    file(CREATE_LINK ${HEADERS_DIR} ${CMAKE_CURRENT_BINARY_DIR}/include/${BIGMATH_INCLUDE_NAME} SYMBOLIC)
endif()

add_library(bigmath INTERFACE)
add_library(bigmath::bigmath ALIAS bigmath)

target_include_directories(bigmath INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
    $<BUILD_INTERFACE:${HEADERS_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${BIGMATH_INCLUDE_NAME}>
)

target_link_libraries(bigmath INTERFACE cpp-core-utils::cpp-core-utils)

install(TARGETS bigmath
    EXPORT bigmathTargets
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} ${CMAKE_INSTALL_INCLUDEDIR}/${BIGMATH_INCLUDE_NAME}
)

install(DIRECTORY ${HEADERS_DIR}/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${BIGMATH_INCLUDE_NAME}
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)

if(BIGMATH_CUSTOM_INSTALL_DIR)
    install(DIRECTORY ${HEADERS_DIR}/
        DESTINATION ${BIGMATH_CUSTOM_INSTALL_DIR}
        FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
    )
endif()

install(EXPORT bigmathTargets
    FILE bigmathTargets.cmake
    NAMESPACE bigmath::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/bigmath
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/bigmathConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/bigmathConfig.cmake"
    "include(CMakeFindDependencyMacro)
find_dependency(cpp-core-utils CONFIG REQUIRED)
include(\"\${CMAKE_CURRENT_LIST_DIR}/bigmathTargets.cmake\")
"
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/bigmathConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/bigmathConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/bigmath
)

if(BIGMATH_BUILD_EXAMPLES)
    add_subdirectory(${EXAMPLES_DIR})
endif()
