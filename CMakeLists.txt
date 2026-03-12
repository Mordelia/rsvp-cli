cmake_minimum_required(VERSION 3.10)
project(RSVP)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use ncursesw (wide character version) for UTF-8 support
set(CURSES_NEED_WIDE TRUE)
find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSESW REQUIRED ncursesw)
include_directories(${NCURSESW_INCLUDE_DIRS})

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

# Source files
set(SOURCES
    src/main.cpp
    src/rsvp_reader.cpp
    src/text_parser.cpp
    src/ui/display.cpp
)

# Create executable
add_executable(rsvp ${SOURCES})

# Link ncursesw library
target_link_libraries(rsvp PRIVATE ${NCURSESW_LIBRARIES})
