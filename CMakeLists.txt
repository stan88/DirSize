cmake_minimum_required(VERSION 3.20)
project(DirSize VERSION 0.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Static CRT: users do not need the VC++ Redistributable.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_compile_definitions(
    _WIN32_WINNT=0x0A00
    WINVER=0x0A00
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)
add_compile_options(/utf-8 /W4 /permissive-)

# AddressSanitizer build for tests: cmake -DDIRSIZE_ASAN=ON (use the Release
# config; Debug adds /RTC1, which ASan does not support). With /MT the exe
# needs clang_rt.asan_dynamic-x86_64.dll from the MSVC tools bin folder.
option(DIRSIZE_ASAN "Build with /fsanitize=address" OFF)
if(DIRSIZE_ASAN)
    add_compile_options(/fsanitize=address /Zi)
    add_link_options(/INCREMENTAL:NO /DEBUG)
endif()

add_library(dirsize_core STATIC
    src/core/path_util.cpp
    src/core/dir_walker.cpp
    src/core/dir_listing.cpp
    src/core/index.cpp
    src/core/layout_parser.cpp
    src/core/layout_index_builder.cpp
    src/core/walk_index.cpp
    src/core/ntfs_index.cpp
    src/core/live_index.cpp
    src/core/usn_parser.cpp
    src/core/ntfs_live.cpp
    src/core/crc32.cpp
    src/core/index_cache.cpp
    src/core/cache_store.cpp
)
target_include_directories(dirsize_core PUBLIC src)
target_link_libraries(dirsize_core PUBLIC shell32 ole32 advapi32)

# Phase 4 service components.
add_library(dirsize_service STATIC
    src/service/protocol.cpp
    src/service/access.cpp
    src/service/volume_worker.cpp
    src/service/pipe_server.cpp
    src/service/service_core.cpp
    src/client/pipe_client.cpp
)
target_include_directories(dirsize_service PUBLIC src)
target_link_libraries(dirsize_service PUBLIC dirsize_core)

# Phase 6: string tables from lang/<locale>.json (lang/README.md). The glob
# picks up a new language file at the next build (CONFIGURE_DEPENDS).
file(GLOB DIRSIZE_LANG_FILES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/lang/*.json)
set(DIRSIZE_GEN ${CMAKE_BINARY_DIR}/generated)
set(DIRSIZE_LANG_OUTPUTS ${DIRSIZE_GEN}/lang.rc ${DIRSIZE_GEN}/languages.inc ${DIRSIZE_GEN}/lang_expected.inc)
add_custom_command(
    OUTPUT ${DIRSIZE_LANG_OUTPUTS}
    COMMAND ${CMAKE_COMMAND} -DLANG_DIR=${CMAKE_SOURCE_DIR}/lang
            -DIDS_HEADER=${CMAKE_SOURCE_DIR}/src/ui/string_ids.h -DOUT_DIR=${DIRSIZE_GEN}
            -P ${CMAKE_SOURCE_DIR}/cmake/gen_lang.cmake
    DEPENDS ${DIRSIZE_LANG_FILES} ${CMAKE_SOURCE_DIR}/cmake/gen_lang.cmake ${CMAKE_SOURCE_DIR}/src/ui/string_ids.h
    COMMENT "Generating string tables from lang/*.json"
    VERBATIM)
add_custom_target(dirsize_lang DEPENDS ${DIRSIZE_LANG_OUTPUTS})

# Phase 6: version information for a shipped exe (cmake/version.rc.in). The
# version is project(VERSION) above. The copyright line is also shown in the
# "About DirSize" dialog (DIRSIZE_COPYRIGHT below).
set(DIRSIZE_COPYRIGHT "Copyright (c) 2026 Stanley. MIT License.")
function(dirsize_add_version target description)
    set(VER_NAME ${target})
    set(VER_DESCRIPTION ${description})
    set(VER_MAJOR ${PROJECT_VERSION_MAJOR})
    set(VER_MINOR ${PROJECT_VERSION_MINOR})
    set(VER_PATCH ${PROJECT_VERSION_PATCH})
    set(VER_STRING ${PROJECT_VERSION})
    set(VER_COMPANY "DirSize project")
    set(VER_COPYRIGHT ${DIRSIZE_COPYRIGHT})
    configure_file(${CMAKE_SOURCE_DIR}/cmake/version.rc.in ${DIRSIZE_GEN}/${target}_version.rc @ONLY)
    target_sources(${target} PRIVATE ${DIRSIZE_GEN}/${target}_version.rc)
endfunction()

# Phase 5 front end: pure logic (unit-tested by ui-tests).
add_library(dirsize_ui_core STATIC
    src/ui/format.cpp
    src/ui/list_model.cpp
    src/ui/palette.cpp
    src/ui/placement.cpp
    src/ui/panel_rules.cpp
    src/ui/tree_model.cpp
    src/ui/scroll_geometry.cpp
    src/ui/verb_command.cpp
    src/ui/language.cpp
    src/ui/icon_key.cpp
    src/ui/update_check.cpp
)
target_include_directories(dirsize_ui_core PUBLIC src PRIVATE ${DIRSIZE_GEN})
add_dependencies(dirsize_ui_core dirsize_lang)

# Phase 5 front end: window pieces (theme needs C++/WinRT: WindowsApp.lib).
add_library(dirsize_ui STATIC
    src/ui/strings.cpp
    src/ui/settings.cpp
    src/ui/tip_window.cpp
    src/ui/theme.cpp
    src/ui/size_list.cpp
    src/ui/scroll_strip.cpp
    src/ui/shell_verb.cpp
    src/ui/tree_loader.cpp
    src/ui/folder_tree.cpp
    src/ui/folder_source.cpp
    src/ui/explorer_tracker.cpp
    src/ui/shell_icons.cpp
)
target_link_libraries(dirsize_ui PUBLIC dirsize_ui_core dirsize_service WindowsApp dwmapi ole32 oleaut32 uuid shell32)

# The front end executable (Windows subsystem).
add_executable(dirsize WIN32 src/app/main.cpp src/app/panel.cpp src/app/update_client.cpp src/app/about_dialog.cpp src/app/dirsize.rc ${DIRSIZE_GEN}/lang.rc
    src/app/dirsize.manifest)
add_dependencies(dirsize dirsize_lang)
# winhttp: "Check for updates" (src/app/update_client.cpp), the only network
# code; dirsize.exe only, never the service or the command-line tool.
target_link_libraries(dirsize PRIVATE dirsize_ui winhttp)
target_compile_definitions(dirsize PRIVATE DIRSIZE_VERSION="${PROJECT_VERSION}" DIRSIZE_COPYRIGHT="${DIRSIZE_COPYRIGHT}")
dirsize_add_version(dirsize "DirSize")

add_executable(dirsize-cli src/cli/main.cpp)
target_link_libraries(dirsize-cli PRIVATE dirsize_service psapi)
dirsize_add_version(dirsize-cli "DirSize command-line tool")

# The Windows service (docs/DESIGN-phase4.md).
add_executable(dirsize-service src/service/service_main.cpp)
target_link_libraries(dirsize-service PRIVATE dirsize_service)
dirsize_add_version(dirsize-service "DirSize service")

# Phase 2 feasibility probe (measurement only, not shipped).
add_executable(layout-probe tools/layout_probe.cpp)
target_link_libraries(layout-probe PRIVATE dirsize_core psapi)

# Phase 3 feasibility probe (measurement only, not shipped).
add_executable(usn-probe tools/usn_probe.cpp)
target_link_libraries(usn-probe PRIVATE dirsize_core)

# Phase 4 feasibility probe (measurement only, not shipped).
add_executable(service-probe tools/service_probe.cpp)
target_link_libraries(service-probe PRIVATE dirsize_core)

# Phase 5 feasibility probe (measurement only, not shipped).
add_executable(explorer-probe tools/explorer_probe.cpp)
target_link_libraries(explorer-probe PRIVATE ole32 oleaut32 uuid shell32 dwmapi)

# Phase 6 feasibility probe (measurement only, not shipped).
add_executable(lang-probe tools/lang_probe.cpp tools/lang_probe.rc)

# Unit tests (no elevation needed): ctest -C Release
enable_testing()
add_executable(core-tests tests/core_tests.cpp)
target_link_libraries(core-tests PRIVATE dirsize_core)
add_test(NAME core-tests COMMAND core-tests)
add_executable(live-tests tests/live_index_tests.cpp)
target_link_libraries(live-tests PRIVATE dirsize_core)
add_test(NAME live-tests COMMAND live-tests)
add_executable(service-tests tests/service_tests.cpp)
target_link_libraries(service-tests PRIVATE dirsize_service)
add_test(NAME service-tests COMMAND service-tests)
# ui-tests carries the string tables too, to check every language loads.
add_executable(ui-tests tests/ui_tests.cpp ${DIRSIZE_GEN}/lang.rc)
target_include_directories(ui-tests PRIVATE ${DIRSIZE_GEN})
target_link_libraries(ui-tests PRIVATE dirsize_ui_core shell32)
add_dependencies(ui-tests dirsize_lang)
add_test(NAME ui-tests COMMAND ui-tests)
