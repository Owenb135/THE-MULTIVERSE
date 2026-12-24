cmake_minimum_required(VERSION 3.12)
project(TheMultiverse)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Point CPack to your copyright/license file
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")


# 1. Find SFML 2 Audio; SFML 3 is not compatible with this codebase yet.
find_package(SFML 2 COMPONENTS audio QUIET)
option(MULTIVERSE_REQUIRE_AUDIO "Fail configuration when SFML 2 audio is unavailable" OFF)

# Define source files
set(SOURCES
	src/TetrisX.cpp
	src/TetrisX_completion.cpp
	src/TetrisX_setup.cpp
	src/TetrisX_loop.cpp
	src/TetrisX_spawn.cpp
	src/TetrisX_draw.cpp
	src/TetrisX_move.cpp
	src/TetrisX_rotate.cpp
    src/multiverse_main.cpp
    src/core.cpp
    src/audio.cpp
    src/updater.cpp
    src/updater_windows.cpp
    src/guessing_game.cpp
    src/personality_modules.cpp
    src/game_modules.cpp
    src/SnakeGame.cpp
    src/PongGame.cpp
    src/menu.cpp
    src/test.cpp
    src/reptor-tasks.cpp
    "src/Coder's Ttype.cpp"
        src/multiverse_main.h
)

if(WIN32)
	enable_language(RC)
	list(APPEND SOURCES windows_resources.rc)
endif()

# Create the application
add_executable(MultiverseApp ${SOURCES})
target_include_directories(MultiverseApp PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

# 2. Link SFML Audio to your executable
if(SFML_FOUND)
	target_link_libraries(MultiverseApp PRIVATE sfml-audio)
elseif(MULTIVERSE_REQUIRE_AUDIO)
	message(FATAL_ERROR "SFML 2 audio is required for this build.")
else ()
	message("WARNING: NO SFML FOUND, using NOSOUND")
	set(FLAGS "-DNOSOUND")
endif()
target_compile_definitions(MultiverseApp PRIVATE
	${FLAGS}
        MULTIVERSE_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

# --- CPack Configuration ---
set(CPACK_PACKAGE_NAME "TheMultiverse")
set(CPACK_PACKAGE_VERSION "1.4.9")
set(CPACK_PACKAGE_CONTACT "Owen0963/Owenb135")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "The Multiverse Game")
set(CPACK_PACKAGE_VENDOR "TheMultiverse")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "TheMultiverse")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/VERSION" "${CPACK_PACKAGE_VERSION}\n")

# Include runtime library dependencies for Debian packages.
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_NAME "themultiverse")

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
	set(CPACK_GENERATOR "DEB;TGZ;RPM")
elseif(WIN32)
	set(CPACK_GENERATOR "NSIS")
else()
	set(CPACK_GENERATOR "TGZ")
endif()

# Tell CPack where to install your files on the user's system
install(TARGETS MultiverseApp DESTINATION bin)
install(FILES icon.png DESTINATION share/icons)
install(FILES Multiverse.desktop DESTINATION share/applications)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/VERSION" DESTINATION share/TheMultiverse)

# 3. Install your specific music files from rsc/music directory
install(FILES 
    "rsc/music/chiptune.ogg"
    DESTINATION share/TheMultiverse/music
)
include(CPack)

include(CTest)
if(BUILD_TESTING)
	add_executable(PongGameTests tests/pong_game_test.cpp src/PongGame.cpp)
	target_include_directories(PongGameTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
	add_test(NAME PongGameTests COMMAND PongGameTests)
endif()
