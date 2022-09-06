project(avrestream)
cmake_minimum_required(VERSION 3.10)
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_COLOR_MAKEFILE   ON)
set(CMAKE_C_STANDARD 11)

# Predefine project
SET( CPACK_PACKAGE_NAME  "${PROJECT_NAME}")
SET( CPACK_PACKAGE_VERSION_MAJOR 0)
SET( CPACK_PACKAGE_VERSION_MINOR 1)
SET( CPACK_PACKAGE_VERSION_PATCH 0)


# init CellFrame SDK
add_definitions("-DDAP_VERSION=\"${CPACK_PACKAGE_VERSION_MAJOR}-${CPACK_PACKAGE_VERSION_MINOR}.${CPACK_PACKAGE_VERSION_PATCH}\"")

set(SUBMODULES_NO_BUILD ON)

set(CELLFRAME_MODULES "core chains network cs-none cs-block-poa cs-dag-poa cs-block-ton srv srv-xchange srv-stake-lock srv-stake-pos-delegate")

include (cellframe-sdk/cmake/OS_Detection.cmake)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")
add_subdirectory(cellframe-sdk)

set(CELLFRAME_PLUGIN_LIB_TARGET "${PROJECT_NAME}")

set(CELLFRAME_PLUGIN_LIB_DIR sources)
file(GLOB CELLFRAME_PLUGIN_LIB_SOURCES ${CELLFRAME_PLUGIN_LIB_DIR}/*.c)
file(GLOB CELLFRAME_PLUGIN_LIB_HEADERS ${CELLFRAME_PLUGIN_LIB_DIR}/include/*.h)

add_library(${PROJECT_NAME} SHARED
    ${CELLFRAME_PLUGIN_LIB_SOURCES}
    ${CELLFRAME_PLUGIN_LIB_HEADERS}
)

if (DARWIN)
    set_property(TARGET ${PROJECT_NAME} APPEND_STRING PROPERTY LINK_FLAGS "-D_GNU_SOURCE -flat_namespace")
else()
    set_property(TARGET ${PROJECT_NAME} APPEND_STRING PROPERTY LINK_FLAGS "-D_GNU_SOURCE")
endif()

find_package(PkgConfig REQUIRED)
pkg_search_module(GLIB REQUIRED glib-2.0)
pkg_search_module(GST REQUIRED gstreamer-1.0>=1.6 )
pkg_search_module(GST_PLUGINS_BASE REQUIRED gstreamer-plugins-base-1.0>=1.6 )
pkg_search_module(GST_APP REQUIRED gstreamer-app-1.0>=1.6 )

set(CELLFRAME_PLUGIN_LIB_LIBRARIES cellframe-sdk )

target_link_libraries(${CELLFRAME_PLUGIN_LIB_TARGET} ${CELLFRAME_PLUGIN_LIB_LIBRARIES} ${GLIB_LIBRARIES} ${GST_LIBRARIES} ${GST_PLUGINS_BASE_LIBRARIES} ${GST_APP_LIBRARIES} pthread)
#target_link_libraries(${CELLFRAME_PLUGIN_LIB_TARGET} )
include_directories(cellframe-sdk/dap-sdk/core/include)

include_directories(${CELLFRAME_PLUGIN_LIB_DIR}/include)
target_include_directories(${PROJECT_NAME} INTERFACE .)
target_include_directories(${PROJECT_NAME} PRIVATE ${GST_INCLUDE_DIRS} ${GST_PLUGINS_BASE_INCLUDE_DIRS} ${GST_APP_INCLUDE_DIRS})
message("[*] GSTREAMER_INCLUDE: ${GST_INCLUDE_DIRS} ${GST_PLUGINS_BASE_INCLUDE_DIRS} ${GST_APP_INCLUDE_DIRS}")
message("[*] Linux package setup")

SET( CPACK_GENERATOR "DEB")
SET( CPACK_SYSTEM_TYPE "debian")
SET( CPACK_SYSTEM_ARCH "amd64")
SET( CPACK_SYSTEM_NAME "${CPACK_SYSTEM_TYPE}-${CPACK_SYSTEM_ARCH}")
if(CMAKE_BUILD_TYPE MATCHES Debug)
    SET( CPACK_SYSTEM_NAME "${CPACK_SYSTEM_NAME}-dbg" )
endif()
SET( CPACK_PACKAGE_VERSION "${CPACK_PACKAGE_VERSION_MAJOR}.${CPACK_PACKAGE_VERSION_MINOR}-${CPACK_PACKAGE_VERSION_PATCH}")
SET( CPACK_DEBIAN_PACKAGE_MAINTAINER "Aleksandr Vodianov <dmitriy.gerasimov@demlabs.net>" )
SET( CPACK_DEBIAN_PACKAGE_DESCRIPTION_SUMMARY "CellFrame Node Plugin AVReStream https://cellframe.net" )
SET( CPACK_DEBIAN_PACKAGE_DESCRIPTION   "CellFrame Node Plugin AVReStream" )
SET( CPACK_DEBIAN_PACKAGE_SECTION "libs")
SET( CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
INSTALL( TARGETS ${PROJECT_NAME} LIBRARY DESTINATION /opt/cellframe-node/var/lib/plugins )

INCLUDE(CPack)
