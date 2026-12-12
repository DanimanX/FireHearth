cmake_minimum_required(VERSION 3.20)
project(FireHearthRecomp VERSION 0.1.0 LANGUAGES C CXX)

# Native PC recompilation of Magic Knight Rayearth (Sega Saturn, USA), built on the FireHearth
# decompilation in ../src. Host layer modelled on ReplicantGaiden (SDL3 desktop, SDL2 handhelds).

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(FH_SDL2 "Build the host against the system SDL2 (handhelds whose firmware SDL2 drives the GPU)" OFF)
if(FH_SDL2)
  find_package(SDL2 REQUIRED)
  set(FH_SDL_TARGET SDL2::SDL2)
else()
  option(FH_FETCH_SDL "Download and build SDL3 if no system SDL3 is found" ON)
  find_package(SDL3 CONFIG QUIET)
  if(NOT SDL3_FOUND)
    if(NOT FH_FETCH_SDL)
      message(FATAL_ERROR "SDL3 not found (install it or configure with -DFH_FETCH_SDL=ON)")
    endif()
    include(FetchContent)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3 URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.0/SDL3-3.4.0.tar.gz)
    FetchContent_MakeAvailable(SDL3)
  endif()
  set(FH_SDL_TARGET SDL3::SDL3)
endif()

# Disc image access (.cue/.bin, .iso): the CD block HLE reads through this.
add_library(fhdisc STATIC src/disc/disc.c)
target_include_directories(fhdisc PUBLIC src/disc)
target_compile_options(fhdisc PRIVATE -Wall -Wextra)

# Musashi 68000 (MIT): runs the game's sound driver
add_library(musashi STATIC
  third_party/musashi/m68kcpu.c
  third_party/musashi/m68kops.c
  third_party/musashi/m68kdasm.c
  third_party/musashi/softfloat/softfloat.c)
target_include_directories(musashi PUBLIC third_party/musashi)
target_compile_options(musashi PRIVATE -w)
target_link_libraries(musashi PUBLIC m)

# The Saturn machine: SH-2 interpreter, SCU, SMPC, CD block HLE, VDP1, VDP2, SCSP, BIOS HLE
add_library(fhmachine STATIC
  src/machine/sh2.c
  src/machine/saturn.c
  src/machine/bios.c
  src/machine/scu.c
  src/machine/smpc.c
  src/machine/cdblock.c
  src/machine/vdp1.c
  src/machine/vdp2.c
  src/machine/scsp.c)
target_include_directories(fhmachine PUBLIC src/machine)
target_link_libraries(fhmachine PUBLIC fhdisc musashi)
target_compile_options(fhmachine PRIVATE -Wall -Wextra)

add_executable(fhrun tools/fhrun.c)
target_link_libraries(fhrun PRIVATE fhmachine)

add_library(fhvideo STATIC src/video/test_card.c)
target_include_directories(fhvideo PUBLIC src/video)
target_compile_options(fhvideo PRIVATE -Wall -Wextra)

add_library(fhimage STATIC src/host/image.c)
target_include_directories(fhimage PUBLIC src/host third_party/stb)
target_compile_options(fhimage PRIVATE -w)

add_executable(firehearth
  src/host/main.cpp
  src/host/bezel.cpp
  src/host/menu.cpp)
target_link_libraries(firehearth PRIVATE ${FH_SDL_TARGET} fhdisc fhvideo fhimage)
target_compile_options(firehearth PRIVATE -Wall -Wextra)
target_compile_definitions(firehearth PRIVATE FH_VERSION="${PROJECT_VERSION}"
                                              FH_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")
if(FH_SDL2)
  target_compile_definitions(firehearth PRIVATE RG_SDL2=1)
  target_link_libraries(firehearth PRIVATE ${CMAKE_DL_LIBS})
endif()
option(FH_STATIC_CXX "Link libstdc++/libgcc statically (handheld builds made on an old glibc)" OFF)
if(FH_STATIC_CXX)
  target_link_options(firehearth PRIVATE -static-libstdc++ -static-libgcc)
endif()
if(MINGW)
  target_link_options(firehearth PRIVATE -static -static-libgcc -static-libstdc++)
endif()

# Ship the bezel next to the executable.
add_custom_command(TARGET firehearth POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/assets/bezel $<TARGET_FILE_DIR:firehearth>/assets/bezel)

add_executable(disc_info tests/disc_info.c)
target_link_libraries(disc_info PRIVATE fhdisc)

enable_testing()
add_test(NAME no_disc_message COMMAND firehearth)
set_tests_properties(no_disc_message PROPERTIES PASS_REGULAR_EXPRESSION "disc not found" WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
add_test(NAME bezel_preview COMMAND firehearth --bezel-preview ${CMAKE_BINARY_DIR}/bezel_preview.bmp)
set_tests_properties(bezel_preview PROPERTIES ENVIRONMENT "SDL_VIDEO_DRIVER=dummy")
# With FH_TEST_DISC=/path/to/disc.cue the real disc is checked too.
if(DEFINED ENV{FH_TEST_DISC})
  add_test(NAME disc_check COMMAND firehearth --check "$ENV{FH_TEST_DISC}")
  set_tests_properties(disc_check PROPERTIES PASS_REGULAR_EXPRESSION "crc32 7fb0c226")
endif()
