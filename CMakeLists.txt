# JA2 1.13 r7609 native Linux build (Phase A: compile + link headless with stubs).
# Source lists are generated from the upstream VS2010 projects: tools/gen-cmake-sources.py -> cmake/ja2-sources.cmake
cmake_minimum_required(VERSION 3.16)
project(ja2native C CXX)
# D-032: the Linux aarch64 build must run on a Khadas VIM1S (Cortex-A35, ARMv8.0-A): baseline ISA only, NEON allowed
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64|ARM64)$")
  add_compile_options(-march=armv8-a -mtune=cortex-a35)
endif()

set(JA2_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(JA2_PLATFORM_DIR ${JA2_SRC_DIR}/platform)
include(cmake/ja2-sources.cmake)

set(JA2_LANGUAGE ENGLISH CACHE STRING "Game language define (ENGLISH, GERMAN, RUSSIAN, ...)")
option(JA2_EDITOR "Build the map editor (JA2EDITOR/JA2BETAVERSION)" OFF)
option(JA2_NO_MULTIPLAYER "Compile out multiplayer (RakNet/Winsock)" ON)
option(JA2_UB "Build Jagged Alliance 2: Unfinished Business (JA2UB + JA2UBMAPS)" OFF)
option(JA2_PLUS_AI "Build Tactical AI Plus engine (sevenfm/Ja2_AI + travnik/Ja2_AI_travnik)" OFF)

# D-011: C++14 with GNU extensions; signed char like MSVC (aarch64 default is unsigned).
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_C_STANDARD 99)
# P-1: upstream relies on MSVC keeping null checks of `this` (e.g. OBJECTTYPE::exists() returns this && ...,
# called on FindAttachment...() == NULL; ~80 such checks). GCC/Clang assume this != NULL and delete them, which
# crashed the first enemy shot (UseGun -> pAttachment->exists()). Keep them, as MSVC does.
add_compile_options(-fno-delete-null-pointer-checks)
option(JA2_LTO "Enable Link-Time Optimization for Release builds" ON)
set(ja2_sanitizer_flags "${CMAKE_C_FLAGS} ${CMAKE_CXX_FLAGS} ${CMAKE_EXE_LINKER_FLAGS} ${CMAKE_C_FLAGS_RELEASE} ${CMAKE_CXX_FLAGS_RELEASE} ${CMAKE_EXE_LINKER_FLAGS_RELEASE}")
string(FIND "${ja2_sanitizer_flags}" "-fsanitize=" ja2_sanitizer_pos)
if(JA2_LTO AND CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT JA2_ASAN AND NOT JA2_UBSAN
   AND ja2_sanitizer_pos EQUAL -1
   AND (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang"))
  include(CheckIPOSupported)
  check_ipo_supported(RESULT ja2_ipo_ok OUTPUT ja2_ipo_err)
  if(ja2_ipo_ok)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
    add_link_options(-fno-delete-null-pointer-checks)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND ((NOT WIN32 AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 10.1) OR (WIN32 AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 11)))
      add_link_options(-flto=auto)
    endif()
    message(STATUS "JA2_LTO: enabled IPO/LTO for Release builds")
  else()
    message(WARNING "JA2_LTO: IPO/LTO unsupported: ${ja2_ipo_err}")
  endif()
endif()
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  # Clang marks member-function this as nonnull regardless of the flag, so upstream this==NULL checks may be removed
  message(WARNING "Clang build: upstream code relies on this==NULL checks; GCC is the supported compiler (P-1 review)")
endif()

# ---- bundled third-party libraries ----
add_library(ja2_zlib STATIC
  src/ext/zlib/adler32.c src/ext/zlib/compress.c src/ext/zlib/crc32.c src/ext/zlib/deflate.c
  src/ext/zlib/gzclose.c src/ext/zlib/gzlib.c src/ext/zlib/gzread.c src/ext/zlib/gzwrite.c
  src/ext/zlib/infback.c src/ext/zlib/inffast.c src/ext/zlib/inflate.c src/ext/zlib/inftrees.c
  src/ext/zlib/trees.c src/ext/zlib/uncompr.c src/ext/zlib/zutil.c)
target_include_directories(ja2_zlib PUBLIC src/ext/zlib)
target_compile_options(ja2_zlib PRIVATE -w)
target_compile_definitions(ja2_zlib PRIVATE HAVE_UNISTD_H)

add_library(ja2_png STATIC
  src/ext/libpng/png.c src/ext/libpng/pngerror.c src/ext/libpng/pngget.c src/ext/libpng/pngmem.c
  src/ext/libpng/pngpread.c src/ext/libpng/pngread.c src/ext/libpng/pngrio.c src/ext/libpng/pngrtran.c
  src/ext/libpng/pngrutil.c src/ext/libpng/pngset.c src/ext/libpng/pngtrans.c src/ext/libpng/pngwio.c
  src/ext/libpng/pngwrite.c src/ext/libpng/pngwtran.c src/ext/libpng/pngwutil.c)
target_include_directories(ja2_png PUBLIC src/ext/libpng)
target_link_libraries(ja2_png PUBLIC ja2_zlib)
target_compile_definitions(ja2_png PRIVATE PNG_NO_MMX_CODE PNG_NO_ASSEMBLER_CODE)
target_compile_options(ja2_png PRIVATE -w)

# stb_vorbis v1.22 (public domain / MIT, see LICENSES.md): Ogg Vorbis decode for the native
# SDL2 audio backend (D-041); upstream file, compiled as C, warnings off like the other ext libs
add_library(ja2_vorbis STATIC src/ext/stb_vorbis/stb_vorbis.c)
target_compile_options(ja2_vorbis PRIVATE -w)

add_library(ja2_mp3 STATIC src/ext/dr_mp3/dr_mp3.c)
target_include_directories(ja2_mp3 PUBLIC src/ext/dr_mp3)
target_compile_options(ja2_mp3 PRIVATE -w)

add_library(ja2_binkdec STATIC
  src/ext/libbinkdec/src/avfft.c
  src/ext/libbinkdec/src/BinkAudio.cpp
  src/ext/libbinkdec/src/BinkDecoder.cpp
  src/ext/libbinkdec/src/BinkVideo.cpp
  src/ext/libbinkdec/src/BitReader.cpp
  src/ext/libbinkdec/src/dct.c
  src/ext/libbinkdec/src/dct32.c
  src/ext/libbinkdec/src/fft.c
  src/ext/libbinkdec/src/FileStream.cpp
  src/ext/libbinkdec/src/HuffmanVLC.cpp
  src/ext/libbinkdec/src/interface.cpp
  src/ext/libbinkdec/src/mdct.c
  src/ext/libbinkdec/src/rdft.c
  src/ext/libbinkdec/src/Util.cpp)
target_include_directories(ja2_binkdec PUBLIC src/ext/libbinkdec/interface PRIVATE src/ext/libbinkdec/include)
target_compile_options(ja2_binkdec PRIVATE -w)

add_library(ja2_support_finance STATIC src/platform/support_finance_disk.c)
set_target_properties(ja2_support_finance PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)

# libsmacker (LGPL-2.1, see LICENSES.md and src/ext/libsmacker/COPYING): Smacker (.smk) video
# decode for the native player (src/platform/ja2_smk.cpp, A-D6/D-043, ROADMAP phase D)
add_library(ja2_smacker STATIC src/ext/libsmacker/smacker.c)
target_compile_options(ja2_smacker PRIVATE -w -fsigned-char)

set(BFVFS_WITH_SLF ON CACHE BOOL "" FORCE)
set(BFVFS_WITH_7ZIP ON CACHE BOOL "" FORCE)
set(BUILD_BFVFS_SHARED OFF CACHE BOOL "" FORCE)
add_subdirectory(src/ext/VFS EXCLUDE_FROM_ALL)

# JA2_STATIC_DEPS (release packages, 1.0.1+): link lua5.1, expat, libstdc++ and libgcc statically so the binary only
# needs glibc and SDL2 on Linux (a fresh VIM1S / minimal system has no liblua5.1.so.0).
option(JA2_STATIC_DEPS "link lua5.1, expat, libstdc++ and libgcc statically (release packages)" OFF)
if(APPLE)
  list(APPEND CMAKE_PREFIX_PATH /opt/homebrew/opt/expat /opt/homebrew/opt/lua@5.1 /usr/local/opt/expat /usr/local/opt/lua@5.1)
endif()
if(DEFINED JA2_EXPAT_INCLUDE_DIRS AND DEFINED JA2_EXPAT_LIBRARIES AND JA2_EXPAT_LIBRARIES)
  set(EXPAT_INCLUDE_DIRS "${JA2_EXPAT_INCLUDE_DIRS}")
  set(EXPAT_LIBRARIES "${JA2_EXPAT_LIBRARIES}")
else()
  find_package(EXPAT REQUIRED)
endif()
if(DEFINED JA2_LUA51_INCLUDE_DIR AND JA2_LUA51_INCLUDE_DIR)
  set(LUA51_INCLUDE_DIR "${JA2_LUA51_INCLUDE_DIR}")
else()
  find_path(LUA51_INCLUDE_DIR lua.h PATH_SUFFIXES lua5.1)
endif()
if(JA2_STATIC_DEPS)
  if(DEFINED JA2_LUA51_LIBRARY AND JA2_LUA51_LIBRARY)
    set(LUA51_LIBRARY "${JA2_LUA51_LIBRARY}")
  else()
    find_library(LUA51_STATIC_LIBRARY NAMES liblua5.1.a liblua51.a)
    set(LUA51_LIBRARY "${LUA51_STATIC_LIBRARY}")
  endif()
  if(NOT APPLE AND NOT WIN32)
    find_library(EXPAT_STATIC_LIBRARY NAMES libexpat.a)
    if(NOT LUA51_LIBRARY OR NOT EXPAT_STATIC_LIBRARY)
      message(FATAL_ERROR "JA2_STATIC_DEPS: liblua5.1.a / libexpat.a not found (Debian/Ubuntu: liblua5.1-0-dev libexpat1-dev)")
    endif()
    set(EXPAT_LIBRARIES ${EXPAT_STATIC_LIBRARY})
  elseif(NOT LUA51_LIBRARY OR NOT EXPAT_LIBRARIES)
    message(FATAL_ERROR "JA2_STATIC_DEPS: static lua5.1 / expat libraries not configured")
  endif()
else()
  if(DEFINED JA2_LUA51_LIBRARY AND JA2_LUA51_LIBRARY)
    set(LUA51_LIBRARY "${JA2_LUA51_LIBRARY}")
  else()
    find_library(LUA51_LIBRARY NAMES lua5.1 lua51)
  endif()
endif()
find_package(Threads REQUIRED)
option(JA2_SDL "SDL2 window, input and presentation (D-026); OFF builds the headless Phase-A stubs" ON)
if(JA2_SDL)
  if(DEFINED JA2_SDL2_INCLUDE_DIRS AND DEFINED JA2_SDL2_LIBRARIES AND JA2_SDL2_LIBRARIES)
    if(NOT TARGET PkgConfig::SDL2)
      add_library(PkgConfig::SDL2 INTERFACE IMPORTED)
      set_target_properties(PkgConfig::SDL2 PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${JA2_SDL2_INCLUDE_DIRS}"
        INTERFACE_LINK_LIBRARIES "${JA2_SDL2_LIBRARIES}")
    endif()
  else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2>=2.0.18)
  endif()
endif()

# ---- game ----
set(JA2_TACTICAL_AI_DIR TacticalAI)
if(JA2_PLUS_AI)
  set(JA2_TACTICAL_AI_DIR TacticalAI_PlusAI)
  file(GLOB JA2_SRC_TacticalAI CONFIGURE_DEPENDS "${JA2_SRC_DIR}/${JA2_TACTICAL_AI_DIR}/*.cpp")
  list(APPEND JA2_SRC_Tactical "${JA2_SRC_DIR}/Tactical/ArtillerySAM.cpp")
endif()
set(JA2_MODULE_DIRS . Utils TileEngine ${JA2_TACTICAL_AI_DIR} ModularizedTacticalAI Tactical Strategic
    "Standard Gaming Platform" Res lua Laptop Multiplayer Editor)
set(JA2_INCLUDES ${JA2_PLATFORM_DIR}/include ${JA2_PLATFORM_DIR})
foreach(d ${JA2_MODULE_DIRS})
  list(APPEND JA2_INCLUDES "${JA2_SRC_DIR}/${d}")
endforeach()
list(APPEND JA2_INCLUDES ${JA2_SRC_DIR}/ext/VFS/include ${JA2_SRC_DIR}/ext/libpng ${JA2_SRC_DIR}/ext/zlib
     ${LUA51_INCLUDE_DIR} ${EXPAT_INCLUDE_DIRS})

set(JA2_DEFS JA2 ${JA2_LANGUAGE} CINTERFACE XML_STATIC VFS_STATIC VFS_WITH_SLF VFS_WITH_7ZIP USE_VFS NDEBUG JA2_NATIVE)
if(JA2_SDL)
  list(APPEND JA2_DEFS JA2_SDL)
  if(WIN32)
    list(APPEND JA2_DEFS SDL_MAIN_HANDLED)
  endif()
endif()
if(JA2_NO_MULTIPLAYER)
  list(APPEND JA2_DEFS JA2_NO_MULTIPLAYER)
endif()
if(JA2_EDITOR)
  list(APPEND JA2_DEFS JA2EDITOR JA2BETAVERSION)
endif()
if(JA2_UB)
  list(APPEND JA2_DEFS JA2UB JA2UBMAPS)
endif()
if(JA2_PLUS_AI)
  list(APPEND JA2_DEFS JA2_PLUS_AI)
endif()

# Debt (BACKLOG A-D1): silenced warnings, to be reduced after Phase A.
# -fpermissive removed 2026-11-09 (A-D1e): all permissive error classes zeroed (extra qualification,
# address of rvalue, const char*->char* conversions, out-of-class member declarations, extern/static).
set(JA2_CXX_FLAGS -fsigned-char -fno-strict-aliasing -w
    -include ${JA2_PLATFORM_DIR}/ja2_compat.h)
# A-D1 steps: JA2_WARN_AUDIT=ON drops -w for a separate audit build and turns on the warning classes being
# cleaned up (B-D18 pointer-size arithmetic; A-D1 small classes multichar/format-overflow/format-security/
# enum-compare/pointer-arith, zeroed 2026-11-09; A-D1b pointer<->int cast class, zeroed 2026-11-09; A-D1c narrowing zeroed 2026-11-09, -Wno-error=narrowing dropped so constant narrowing hard-errors again).
# Not for normal builds.
option(JA2_WARN_AUDIT "audit build: selected warnings instead of -w" OFF)
set(JA2_C_ONLY_FLAGS "")
if(JA2_WARN_AUDIT)
  list(REMOVE_ITEM JA2_CXX_FLAGS -w)
  list(APPEND JA2_CXX_FLAGS -Wsizeof-pointer-memaccess -Wsizeof-pointer-div -Wsizeof-array-argument
       -Wmultichar -Wenum-compare -Wpointer-arith -Wformat -Wformat-security -Wformat-overflow
       -Wnarrowing -Wno-write-strings -Wno-attributes -Wno-invalid-offsetof -Wno-conversion-null)
  # A-D1b: -Wpointer-to-int-cast/-Wint-to-pointer-cast exist for C/ObjC only. On this all-C++ game tree they
  # never fired and only produced one "command-line option ... not valid for C++" cc1plus warning per C++ TU
  # (the audit's former "514 pointer-to-int-cast" count was exactly that noise). Scoped to C compilations
  # (COMPILE_LANGUAGE:C; inert today, activates if a .c file ever joins a JA2 module).
  set(JA2_C_ONLY_FLAGS $<$<COMPILE_LANGUAGE:C>:-Wpointer-to-int-cast> $<$<COMPILE_LANGUAGE:C>:-Wint-to-pointer-cast>)
endif()

set(JA2_MODULES SGP Utils TileEngine Tactical TacticalAI ModularizedTacticalAI Strategic Laptop LuaGlue Main)
if(JA2_EDITOR)
  list(APPEND JA2_MODULES Editor)
  if((UNIX OR WIN32) AND "JA2_NATIVE" IN_LIST JA2_DEFS)
    list(APPEND JA2_SRC_Editor
      "${JA2_SRC_DIR}/Editor/aimnas_sector_recipe.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_map_tools.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_h13_recipe.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_h14_recipe.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_h15_recipe.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_i14_recipe.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_batch_recipe.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_deltas_01.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_deltas_02.cpp"
      "${JA2_SRC_DIR}/Editor/aimnas_deltas_03.cpp")
    # Keep the host workspace adapter separate from the engine's compatibility headers.
    add_library(ja2_aimnas_workspace STATIC "${JA2_SRC_DIR}/Editor/aimnas_recipe_workspace.cpp")
    if(WIN32)
      target_link_libraries(ja2_aimnas_workspace PUBLIC advapi32 ole32 shell32)
    endif()
  endif()
endif()
if(JA2_NO_MULTIPLAYER)
  list(FILTER JA2_SRC_Main EXCLUDE REGEX "/Multiplayer/")
  # MP lobby/score screens (BACKLOG A-8); their entry points are stubbed in src/platform/ja2_stubs_mp.cpp
  list(FILTER JA2_SRC_Main EXCLUDE REGEX "/MP(Chat|Connect|Host|Join|Score)Screen\\.cpp$")
endif()
# Windows-only or proprietary-SDK sources, not built natively (D-018); stubs in src/platform/ja2_stubs_*.cpp
#   ExportStrings: translator tool (Win32 file APIs); Loc::ImportStrings is compiled natively
#   Cinematics Bink: Bink SDK (proprietary); Win Util: DirectSound quick sounds
list(FILTER JA2_SRC_Utils EXCLUDE REGEX "/Utils/(ExportStrings|Cinematics Bink|Win Util)\\.cpp$")
#   Flic.cpp: Win32 DIBSECTION FLI player, no callers
list(FILTER JA2_SRC_SGP EXCLUDE REGEX "/Flic\\.cpp$")
# A-D1f-5: z-strip/tile-redundancy blitters extracted from renderworld.cpp (not in the
# generated upstream list) into their own TU so tests/unit/zstrip_test.cpp can link them
list(APPEND JA2_SRC_TileEngine "${JA2_SRC_DIR}/TileEngine/renderworld_zblitters.cpp")
list(APPEND JA2_SRC_Laptop
  "${JA2_SRC_DIR}/Laptop/FieldWeb.cpp"
  "${JA2_SRC_DIR}/Laptop/FieldWebDaily.cpp"
  "${JA2_SRC_DIR}/Laptop/FieldWebDailyStore.cpp")

if(NOT JA2_EDITOR)
  # ReadInActionItems() is needed by the game itself, not only the editor
  list(APPEND JA2_SRC_Main "${JA2_SRC_DIR}/Editor/XML_ActionItems.cpp")
endif()

foreach(m ${JA2_MODULES})
  add_library(ja2_${m} OBJECT ${JA2_SRC_${m}})
  target_include_directories(ja2_${m} PRIVATE ${JA2_INCLUDES})
  target_compile_definitions(ja2_${m} PRIVATE ${JA2_DEFS})
  target_compile_options(ja2_${m} PRIVATE ${JA2_CXX_FLAGS} ${JA2_C_ONLY_FLAGS})
  if(JA2_SDL)
    target_link_libraries(ja2_${m} PRIVATE PkgConfig::SDL2)
  endif()
  list(APPEND JA2_OBJS $<TARGET_OBJECTS:ja2_${m}>)
endforeach()

if(JA2_WARN_AUDIT)
  target_compile_options(ja2_SGP PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wconversion-null>)
endif()

file(GLOB JA2_PLATFORM_SRC CONFIGURE_DEPENDS ${JA2_PLATFORM_DIR}/*.cpp)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/tactical_actions.c)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/tactical_field.c)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/tactical_aid.c)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/hud_cover.c)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/hud_log.c)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/tactical_roster.c)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/side_fields.c)
list(APPEND JA2_PLATFORM_SRC ${JA2_PLATFORM_DIR}/pad_mapper_layout.c)
set(JA2_MAIN ${JA2_PLATFORM_DIR}/ja2_main_posix.cpp)
set(JA2_WIN32_BRIDGE ${JA2_PLATFORM_DIR}/win32_host_bridge.cpp)
list(REMOVE_ITEM JA2_PLATFORM_SRC "${JA2_MAIN}" "${JA2_WIN32_BRIDGE}")
add_library(ja2_campaign_map STATIC "${JA2_PLATFORM_DIR}/campaign_map_data.c" installer/c/ja2c_json.c)
set_target_properties(ja2_campaign_map PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
target_compile_definitions(ja2_campaign_map PRIVATE JA2_JSON_PARSE_ONLY)
target_include_directories(ja2_campaign_map PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/installer/c")
add_library(ja2_hud_terrain STATIC "${JA2_PLATFORM_DIR}/hud_terrain.c" "${JA2_PLATFORM_DIR}/hud_art.c"
  "${JA2_PLATFORM_DIR}/tracona_sector_names.c")
set_target_properties(ja2_hud_terrain PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
target_include_directories(ja2_hud_terrain PUBLIC "${JA2_PLATFORM_DIR}")

add_executable(ja2n-terrain-inventory EXCLUDE_FROM_ALL
  tools/ja2n_terrain_inventory.cpp "${JA2_PLATFORM_DIR}/hud_terrain_vfs.cpp"
  "${JA2_PLATFORM_DIR}/path_ci.cpp")
target_compile_definitions(ja2n-terrain-inventory PRIVATE VFS_STATIC VFS_WITH_SLF VFS_WITH_7ZIP)
target_include_directories(ja2n-terrain-inventory PRIVATE "${JA2_SRC_DIR}/ext/VFS/include")
target_link_libraries(ja2n-terrain-inventory PRIVATE ja2_hud_terrain bfVFS 7z Threads::Threads)

add_executable(ja2n-hud-art-sti EXCLUDE_FROM_ALL tools/ja2n_hud_art_sti.c)
set_target_properties(ja2n-hud-art-sti PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
target_link_libraries(ja2n-hud-art-sti PRIVATE ja2_hud_terrain ja2_png)

add_library(ja2_platform OBJECT ${JA2_PLATFORM_SRC})
add_library(ja2_strategy_actions STATIC ${JA2_PLATFORM_DIR}/strategy_actions.c)
set_target_properties(ja2_strategy_actions PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
target_include_directories(ja2_platform PRIVATE ${JA2_INCLUDES} ${CMAKE_SOURCE_DIR}/src/ext/libsmacker
  src/ext/libbinkdec/interface src/ext/dr_mp3)
target_compile_definitions(ja2_platform PRIVATE ${JA2_DEFS})
target_compile_options(ja2_platform PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${JA2_CXX_FLAGS}> ${JA2_C_ONLY_FLAGS})
if(WIN32)
  # Compiled WITHOUT src/platform/include so it accesses real Windows SDK headers cleanly.
  add_library(ja2_win32_bridge STATIC "${JA2_WIN32_BRIDGE}")
  target_compile_options(ja2_win32_bridge PRIVATE -O2 -w)
endif()
option(JA2_VIM1S_PROFILE "Count allocations in the static glibc build" OFF)
if(JA2_VIM1S_PROFILE)
  set(JA2_PROFILE_LINK_OPTIONS -Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc)
  target_compile_definitions(ja2_platform PRIVATE JA2N_WRAP_MALLOC)
  add_executable(ja2_profile_smoke EXCLUDE_FROM_ALL
    tests/unit/profile_test.cpp "${JA2_PLATFORM_DIR}/ja2n_profile.cpp")
  target_include_directories(ja2_profile_smoke PRIVATE ${JA2_PLATFORM_DIR})
  target_compile_definitions(ja2_profile_smoke PRIVATE JA2N_WRAP_MALLOC)
  target_compile_options(ja2_profile_smoke PRIVATE -O0)
  target_link_options(ja2_profile_smoke PRIVATE ${JA2_PROFILE_LINK_OPTIONS} -Wl,--wrap=clock_gettime)
  target_link_libraries(ja2_profile_smoke PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
endif()
if(JA2_SDL)
  set(JA2_XBR_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/Shaders/xbr/xbr-lv2-noblend.glsl")
  set(JA2_XBR_EMBED "${CMAKE_CURRENT_BINARY_DIR}/xbr-lv2-noblend.inc")
  add_custom_command(OUTPUT "${JA2_XBR_EMBED}"
    COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/scripts/embed-glsl.sh" "${JA2_XBR_SOURCE}" "${JA2_XBR_EMBED}"
    DEPENDS "${JA2_XBR_SOURCE}" scripts/embed-glsl.sh VERBATIM)
  add_library(ja2_xbr STATIC ${JA2_PLATFORM_DIR}/xbr_gl.c "${JA2_XBR_EMBED}")
  target_include_directories(ja2_xbr PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
  target_link_libraries(ja2_xbr PRIVATE PkgConfig::SDL2)
  add_library(ja2_input_settings STATIC ${JA2_PLATFORM_DIR}/input_settings.c)
  set_target_properties(ja2_input_settings PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
  target_link_libraries(ja2_input_settings PRIVATE PkgConfig::SDL2)
  if(WIN32)
    target_compile_definitions(ja2_input_settings PRIVATE SDL_MAIN_HANDLED)
  endif()
  target_link_libraries(ja2_platform PRIVATE PkgConfig::SDL2)
endif()

set(JA2_EXE_NAME ja2)
if(JA2_UB)
  set(JA2_EXE_NAME ja2-ub)
endif()
if(JA2_PLUS_AI)
  string(APPEND JA2_EXE_NAME "-ai")
endif()
add_executable(${JA2_EXE_NAME} "${JA2_MAIN}")
set(JA2_EXECUTABLES ${JA2_EXE_NAME})
option(JA2_NGPLUS_IMPORT_TEST "Build the headless NG+ import regression test" OFF)
if(JA2_NGPLUS_IMPORT_TEST)
  add_executable(ngplus_import_test tests/ngplus_import_test.cpp)
  list(APPEND JA2_EXECUTABLES ngplus_import_test)
  enable_testing()
  add_test(NAME ngplus_import COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/tests/ngplus-import.sh" $<TARGET_FILE:ngplus_import_test>)
endif()

option(JA2_LUA_STARTING_CASH_TEST "Build the r7609 Lua starting cash regression test" OFF)
if(JA2_LUA_STARTING_CASH_TEST)
  add_executable(lua_starting_cash_test tests/lua_starting_cash_test.cpp)
  list(APPEND JA2_EXECUTABLES lua_starting_cash_test)
  enable_testing()
  add_test(NAME lua_starting_cash COMMAND lua_starting_cash_test)
endif()

foreach(exe IN LISTS JA2_EXECUTABLES)
  target_link_libraries(${exe} PRIVATE ja2_strategy_actions)
  if(TARGET ja2_aimnas_workspace)
    target_link_libraries(${exe} PRIVATE ja2_aimnas_workspace)
  endif()
  target_link_libraries(${exe} PRIVATE ja2_campaign_map)
  target_sources(${exe} PRIVATE ${JA2_OBJS} $<TARGET_OBJECTS:ja2_platform>)
  target_link_libraries(${exe} PRIVATE ja2_hud_terrain ja2_mp3 ja2_binkdec)
  target_include_directories(${exe} PRIVATE ${JA2_INCLUDES})
  target_compile_definitions(${exe} PRIVATE ${JA2_DEFS})
  target_compile_options(${exe} PRIVATE ${JA2_CXX_FLAGS} ${JA2_C_ONLY_FLAGS})
  if(WIN32)
    if(NOT JA2_SDL)
      target_compile_definitions(${exe} PRIVATE SDL_MAIN_HANDLED)
    endif()
    target_link_libraries(${exe} PRIVATE bfVFS 7z ja2_png ja2_zlib ja2_vorbis ja2_smacker ja2_support_finance ja2_win32_bridge
      ${EXPAT_LIBRARIES} ${LUA51_LIBRARY} Threads::Threads winmm ole32 uuid imm32 version setupapi gdi32 user32 kernel32)
  else()
    target_link_libraries(${exe} PRIVATE bfVFS 7z ja2_png ja2_zlib ja2_vorbis ja2_smacker ja2_support_finance ${EXPAT_LIBRARIES} ${LUA51_LIBRARY} Threads::Threads ${CMAKE_DL_LIBS})
  endif()
  if(JA2_VIM1S_PROFILE)
    target_link_options(${exe} PRIVATE ${JA2_PROFILE_LINK_OPTIONS})
  endif()
  if(JA2_STATIC_DEPS)
    if(WIN32)
      target_link_options(${exe} PRIVATE -static -static-libstdc++ -static-libgcc)
    elseif(NOT APPLE)
      target_link_libraries(${exe} PRIVATE m)
      target_link_options(${exe} PRIVATE -static-libstdc++ -static-libgcc)
    endif()
  endif()
  if(JA2_SDL)
    target_link_libraries(${exe} PRIVATE ja2_input_settings ja2_xbr PkgConfig::SDL2)
  endif()
endforeach()
