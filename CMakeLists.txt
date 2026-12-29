cmake_minimum_required(VERSION 3.28...3.30)

file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" KEYCUE_VERSION LIMIT_COUNT 1)
if(NOT KEYCUE_VERSION MATCHES "^[0-9]+\\.[0-9]+\\.[0-9]+$")
  message(FATAL_ERROR "VERSION must contain MAJOR.MINOR.PATCH")
endif()

option(KEYCUE_CORE_ONLY "Build platform-neutral tests without OBS/Qt dependencies" OFF)
option(KEYCUE_TEST_DIAGNOSTICS "Expose aggregate state in source properties for local tests" OFF)
if(KEYCUE_CORE_ONLY)
  project(obs-keycue-core VERSION ${KEYCUE_VERSION} LANGUAGES CXX)
else()
  include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/common/bootstrap.cmake" NO_POLICY_SCOPE)
  # On case-insensitive Windows, adding the repo root to includes makes VERSION
  # shadow the C++ standard header <version>. All targets use explicit includes.
  set(CMAKE_INCLUDE_CURRENT_DIR OFF)
  project(${_name} VERSION ${KEYCUE_VERSION} LANGUAGES C CXX)
  if(NOT WIN32)
    message(FATAL_ERROR "The native plugin currently targets Windows x64. Use KEYCUE_CORE_ONLY on other platforms.")
  endif()
  set(ENABLE_FRONTEND_API ON)
  set(ENABLE_QT ON)
  include(compilerconfig)
  include(defaults)
  include(helpers)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(keycue-core STATIC src/core/keycue.cpp)
target_include_directories(keycue-core PUBLIC src)

include(CTest)
if(BUILD_TESTING)
  add_executable(keycue-core-tests tests/core-tests.cpp)
  target_link_libraries(keycue-core-tests PRIVATE keycue-core)
  add_test(NAME keycue-core COMMAND keycue-core-tests)
  if(WIN32)
    add_executable(keycue-windows-input-tests tests/windows-input-tests.cpp src/platform/windows/input.cpp)
    target_link_libraries(keycue-windows-input-tests PRIVATE keycue-core user32)
    add_test(NAME keycue-windows-input COMMAND keycue-windows-input-tests)
  endif()
endif()

if(NOT KEYCUE_CORE_ONLY)
  find_package(libobs REQUIRED)
  find_package(obs-frontend-api REQUIRED)
  find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
  find_package(nlohmann_json CONFIG REQUIRED)
  add_library(keycue-catalog STATIC src/storage/catalog.cpp)
  target_include_directories(keycue-catalog PUBLIC src)
  target_link_libraries(keycue-catalog PUBLIC keycue-core Qt6::Core nlohmann_json::nlohmann_json)
  qt_add_resources(KEYCUE_BRANDING_RESOURCES src/ui/keycue_branding.qrc)
  add_library(keycue-ui STATIC src/ui/catalog-dock.cpp src/ui/overlay-renderer.cpp src/ui/branding.cpp
    src/platform/windows/names.cpp ${KEYCUE_BRANDING_RESOURCES})
  target_link_libraries(keycue-ui PUBLIC keycue-catalog Qt6::Widgets user32)
  if(BUILD_TESTING)
    add_executable(keycue-branding-tests tests/branding-tests.cpp)
    set_target_properties(keycue-branding-tests PROPERTIES AUTOMOC ON)
    target_compile_definitions(keycue-branding-tests PRIVATE KEYCUE_IMAGES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/images")
    target_link_libraries(keycue-branding-tests PRIVATE keycue-ui)
    add_test(NAME keycue-branding COMMAND keycue-branding-tests)
    set_tests_properties(keycue-branding PROPERTIES
      TIMEOUT 30
      ENVIRONMENT "QT_QPA_PLATFORM=minimal"
      ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>")
    add_executable(keycue-overlay-renderer-tests tests/overlay-renderer-tests.cpp)
    target_link_libraries(keycue-overlay-renderer-tests PRIVATE keycue-ui)
    add_test(NAME keycue-overlay-renderer COMMAND keycue-overlay-renderer-tests)
    set_tests_properties(keycue-overlay-renderer PROPERTIES
      TIMEOUT 30
      ENVIRONMENT "QT_QPA_PLATFORM=minimal"
      ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>")
    add_executable(keycue-ui-tests tests/ui-tests.cpp)
    target_link_libraries(keycue-ui-tests PRIVATE keycue-ui)
    add_test(NAME keycue-ui COMMAND keycue-ui-tests)
    set_tests_properties(keycue-ui PROPERTIES
      TIMEOUT 30
      ENVIRONMENT "QT_QPA_PLATFORM=minimal"
      ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>")
    add_executable(keycue-catalog-tests tests/catalog-tests.cpp src/platform/windows/names.cpp)
    target_link_libraries(keycue-catalog-tests PRIVATE keycue-catalog user32)
    add_test(NAME keycue-catalog COMMAND keycue-catalog-tests)
    set_tests_properties(keycue-catalog PROPERTIES
      ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>")
  endif()
  add_library(${CMAKE_PROJECT_NAME} MODULE src/obs/module.cpp src/obs/source.cpp src/obs/runtime.cpp
    src/platform/windows/input.cpp src/ui/window-picker.cpp)
  target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE keycue-core OBS::libobs OBS::obs-frontend-api
    Qt6::Core Qt6::Gui Qt6::Widgets keycue-ui user32 gdi32)
  target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE src)
  if(KEYCUE_TEST_DIAGNOSTICS)
    target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE KEYCUE_TEST_DIAGNOSTICS)
  endif()
  set_target_properties_plugin(${CMAKE_PROJECT_NAME} PROPERTIES OUTPUT_NAME ${_name})
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/buildspec.json" KEYCUE_BUILDSPEC)
  string(JSON KEYCUE_OBS_SDK GET "${KEYCUE_BUILDSPEC}" dependencies obs-studio version)
  set(KEYCUE_DIAGNOSTICS_JSON false)
  if(KEYCUE_TEST_DIAGNOSTICS)
    set(KEYCUE_DIAGNOSTICS_JSON true)
  endif()
  execute_process(COMMAND git rev-parse HEAD WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    OUTPUT_VARIABLE KEYCUE_SOURCE_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  configure_file(cmake/build-info.json.in "${CMAKE_CURRENT_BINARY_DIR}/build-info.in.json" @ONLY)
  file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/build-info-$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/build-info.in.json")
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/build-info-$<CONFIG>.json" DESTINATION "${_name}" RENAME build-info.json)
  install(FILES VERSION LICENSE THIRD_PARTY.md DESTINATION "${_name}")
  install(DIRECTORY LICENSES/ DESTINATION "${_name}/LICENSES")
endif()
