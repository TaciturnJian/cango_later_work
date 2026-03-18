cmake_minimum_required(VERSION 3.16)

set(CANGOVAR_LIB_NAME later_work)
set(CANGOVAR_LIB_NAMESPACE cango)
set(CANGOVAR_LIB_IDENTIFIER cango_later_work)
set(CANGOVAR_PROJECT_NAME cango-later-work)
set(CANGOVAR_LIB_ALIAS cango::later_work)
set(CANGOVAR_LIB_HEADER_DIR include)
set(CANGOVAR_LIB_TEST_DIR test)

project(${CANGOVAR_PROJECT_NAME}
    VERSION 0.1.0
    DESCRIPTION "用于推迟清理、内存回收等任务的工具，使得这些任务能够出现在与它们管理的资源相同的作用域内，让资源管理更直观。tools that defer jobs like cleaning or deallocating so that they can appear within the same scope as the resource they are managing, and thus be more intuitive to manage resources. "
    HOMEPAGE_URL https://github.com/TaciturnJian/cango_later_work
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)

# Add Header Only Library

add_library(${CANGOVAR_LIB_IDENTIFIER} INTERFACE)
add_library(${CANGOVAR_LIB_ALIAS} ALIAS ${CANGOVAR_LIB_IDENTIFIER})
target_include_directories(${CANGOVAR_LIB_IDENTIFIER}
    INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${CANGOVAR_LIB_HEADER_DIR}>
    $<INSTALL_INTERFACE:${CANGOVAR_LIB_HEADER_DIR}>
)


if(CANGOVAR_BUILD_TESTS)
    add_subdirectory(${CANGOVAR_LIB_TEST_DIR})
endif()

# Install Library Target

include(GNUInstallDirs)

install(
    DIRECTORY ${CANGOVAR_LIB_HEADER_DIR}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    COMPONENT ${CANGOVAR_LIB_IDENTIFIER}_headers
)

install(
    TARGETS ${CANGOVAR_LIB_IDENTIFIER}
    EXPORT ${CANGOVAR_PROJECT_NAME}-targets
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/${CANGOVAR_PROJECT_NAME}-config-version.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/project-config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/${CANGOVAR_PROJECT_NAME}-config.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${CANGOVAR_LIB_IDENTIFIER}
    PATH_VARS CMAKE_INSTALL_INCLUDEDIR
)

