cmake_minimum_required(VERSION 3.10)
project(LCNL VERSION 1.0 LANGUAGES CXX)

# C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find GTK3
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)
pkg_check_modules(JSON_GLIB REQUIRED json-glib-1.0)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${GTK3_INCLUDE_DIRS}
    ${JSON_GLIB_INCLUDE_DIRS}
)

# Link directories
link_directories(
    ${GTK3_LIBRARY_DIRS}
    ${JSON_GLIB_LIBRARY_DIRS}
)

# Add compiler flags
add_definitions(${GTK3_CFLAGS_OTHER})
add_definitions(${JSON_GLIB_CFLAGS_OTHER})

# Source files
set(SOURCES
    src/lcnl.cpp
)

# Create executable
add_executable(lcnl ${SOURCES})

# Link libraries
target_link_libraries(lcnl
    ${GTK3_LIBRARIES}
    ${JSON_GLIB_LIBRARIES}
)

# Installation
install(TARGETS lcnl DESTINATION bin)
install(FILES data/applications.json DESTINATION share/lcnl)

# Desktop file
set(DESKTOP_FILE "${CMAKE_CURRENT_BINARY_DIR}/lcnl.desktop")
file(WRITE ${DESKTOP_FILE}
"[Desktop Entry]
Name=LCNL
Comment=Le Cartable Numérique Linux
Exec=lcnl
Icon=applications-education
Terminal=false
Type=Application
Categories=Education;Utility;
")

install(FILES ${DESKTOP_FILE} DESTINATION share/applications)
