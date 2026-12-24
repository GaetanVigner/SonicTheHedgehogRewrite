# sonic06 - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(sonic06 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Codegen needs the disc (game/default.xex). A tree without it (generated/ copied from a checkout that has it, e.g. a
# Linux build) builds that code as it is: generated/rexglue.cmake (rewritten by every codegen run) is included with
# its codegen step turned into a stamp and without its depfile (written with the other checkout's paths).
# SONIC06_CODEGEN=ON or OFF forces either; AUTO picks ON when game/default.xex exists or nothing was generated.
set(SONIC06_CODEGEN "AUTO" CACHE STRING "Run codegen in the build: ON, OFF or AUTO (when game/default.xex exists)")
set_property(CACHE SONIC06_CODEGEN PROPERTY STRINGS AUTO ON OFF)
set(_sonic06_codegen ${SONIC06_CODEGEN})
if(_sonic06_codegen STREQUAL "AUTO")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/game/default.xex"
     OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/default/sources.cmake")
    set(_sonic06_codegen ON)
  else()
    set(_sonic06_codegen OFF)
  endif()
endif()
if(_sonic06_codegen)
  include(generated/rexglue.cmake)
else()
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/generated/rexglue.cmake" _sonic06_rexglue)
  set(_sonic06_codegen_command
    "COMMAND $<TARGET_FILE:rex::rexglue> codegen \${CMAKE_CURRENT_SOURCE_DIR}/sonic06_manifest.toml")
  set(_sonic06_codegen_depfile "DEPFILE \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.d\"")
  string(FIND "${_sonic06_rexglue}" "${_sonic06_codegen_command}" _sonic06_at_command)
  string(FIND "${_sonic06_rexglue}" "${_sonic06_codegen_depfile}" _sonic06_at_depfile)
  if(_sonic06_at_command EQUAL -1 OR _sonic06_at_depfile EQUAL -1)
    message(FATAL_ERROR "generated/rexglue.cmake: its codegen step is not the expected one; regenerate on the disc's checkout")
  endif()
  string(REPLACE "${_sonic06_codegen_command}"
    "COMMAND \${CMAKE_COMMAND} -E touch \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.build.stamp\""
    _sonic06_rexglue "${_sonic06_rexglue}")
  string(REPLACE "${_sonic06_codegen_depfile}" "" _sonic06_rexglue "${_sonic06_rexglue}")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake" "${_sonic06_rexglue}")
  message(STATUS "Codegen skipped (SONIC06_CODEGEN=${SONIC06_CODEGEN}): the generated code is built as it is")
  include("${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake")
endif()

# Sources
set(SONIC06_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/xdk_natives.cpp
    src/glyph_adapter.cpp
)

if(WIN32)
    add_executable(sonic06 WIN32 ${SONIC06_SOURCES})
else()
    add_executable(sonic06 ${SONIC06_SOURCES})
endif()

rexglue_setup_target(sonic06)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(SONIC06_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
add_subdirectory("${SONIC06_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(sonic06 PRIVATE any360_host_rexglue)
# The C runtime functions Any360 has natives for, bound at build time. default.xex has no fibers (tools/xapi_fibers.py
# finds none), so no any360_bind_xapi_fibers.
any360_bind_xdk_crt(sonic06 "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
# D3DDevice_CreateTexture found by its instructions and bound on Any360's native (tools/d3d_textures.py).
any360_bind_d3d_textures(sonic06 "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
# The D3D device layout of this runtime (d3d_layout.h, sonic06_d3d::kLayout), written at build time from Any360's
# titles/sonic06/d3d_layout.json.
any360_d3d_layout(sonic06 sonic06 "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
# The pad prompts on Any360's glyph sets (src/glyph_adapter.cpp): the sets copied beside the executable.
any360_copy_glyphs(sonic06)
# The picture font reader of the glyph adapter, on fonts laid out as picture.pft (ctest).
enable_testing()
add_executable(sonic06_picture_font_tests tests/picture_font_tests.cpp)
target_include_directories(sonic06_picture_font_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(sonic06_picture_font_tests PRIVATE any360_sys)
add_test(NAME sonic06_picture_font COMMAND sonic06_picture_font_tests)

# -DSONIC06_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(SONIC06_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(SONIC06_ASAN)
  foreach(_asan_target sonic06 any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  # ASan's runtime defines the global operator new / delete: Any360's allocation counter leaves its own out.
  target_compile_definitions(any360_alloc_meter PRIVATE ANY360_ALLOC_METER_NO_OPERATORS)
  target_link_options(sonic06 PRIVATE -fsanitize=address)
endif()

# Line tables for Any360's code and a PDB for the executable (the recompiled title's line tables come from
# REXGLUE_RECOMP_DEBUG_INFO): profiles (any360_gpu_profile) symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(sonic06 PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET sonic06 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:sonic06>
        VERBATIM)
    endif()
  endforeach()
endif()

# Writes the decrypted, decompressed guest image of default.xex (the input of tools/find-missing-functions.py and of
# Any360's analysis tools): cmake --build <dir> --target sonic06_dump_image
add_executable(sonic06_dump_image EXCLUDE_FROM_ALL tools/dump_image/main.cpp)
target_link_libraries(sonic06_dump_image PRIVATE rex::runtime)
if(WIN32)
  add_custom_command(TARGET sonic06_dump_image POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:sonic06_dump_image>"
      VERBATIM)
endif()
