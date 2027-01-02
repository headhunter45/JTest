cmake_minimum_required(VERSION 3.21)

project(JTest
  VERSION 0.1.0
  DESCRIPTION "A Jasmine-style C++ test framework with no external dependencies."
  HOMEPAGE_URL "https://github.com/headhunter45/JTest"
  LANGUAGES CXX)

set(jtest_build_tests_default OFF)
if(PROJECT_IS_TOP_LEVEL)
  include(CTest) # Defines BUILD_TESTING.
  set(jtest_build_tests_default ${BUILD_TESTING})
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
  if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  endif()
endif()

option(JTEST_BUILD_TESTS "Build the JTest tests" ${jtest_build_tests_default})
option(JTEST_BUILD_EXAMPLES "Build the JTest example" ${PROJECT_IS_TOP_LEVEL})
option(JTEST_INSTALL "Generate install rules for JTest" ${PROJECT_IS_TOP_LEVEL})

include(GNUInstallDirs)

file(GLOB JTEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/JTest/*.cpp")
add_library(JTest STATIC ${JTEST_SOURCES})
add_library(JTest::JTest ALIAS JTest)
target_compile_features(JTest PUBLIC cxx_std_17)
target_include_directories(JTest PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
if(MSVC)
  target_compile_options(JTest PUBLIC /utf-8)
endif()

if(JTEST_BUILD_EXAMPLES)
  # Not registered with CTest: some of its tests fail on purpose to show the output.
  add_executable(example examples/example.cpp)
  target_link_libraries(example PRIVATE JTest::JTest)
endif()

if(JTEST_BUILD_TESTS)
  enable_testing()
  add_executable(test_smoke tests/smoke.cpp)
  target_link_libraries(test_smoke PRIVATE JTest::JTest)
  add_test(NAME smoke COMMAND test_smoke)
  add_executable(test_exceptions tests/exceptions.cpp)
  target_link_libraries(test_exceptions PRIVATE JTest::JTest)
  add_test(NAME exceptions COMMAND test_exceptions)
endif()

if(JTEST_INSTALL)
  include(CMakePackageConfigHelpers)
  set(JTEST_CMAKE_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/JTest")

  install(TARGETS JTest EXPORT JTestTargets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
  install(DIRECTORY include/JTest DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
  # JTest has no dependencies, so the exported targets can be the package config itself.
  install(EXPORT JTestTargets NAMESPACE JTest:: FILE JTestConfig.cmake
    DESTINATION "${JTEST_CMAKE_DIR}")
  write_basic_package_version_file(JTestConfigVersion.cmake COMPATIBILITY SameMinorVersion)
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/JTestConfigVersion.cmake"
    DESTINATION "${JTEST_CMAKE_DIR}")
  install(FILES LICENSE DESTINATION "${CMAKE_INSTALL_DOCDIR}")

  if(PROJECT_IS_TOP_LEVEL)
    set(CPACK_PACKAGE_NAME JTest)
    set(CPACK_PACKAGE_VENDOR "Tom Hicks")
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
    set(CPACK_PACKAGE_FILE_NAME
      "JTest-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
    if(WIN32)
      set(CPACK_GENERATOR ZIP)
    else()
      set(CPACK_GENERATOR TGZ)
    endif()
    include(CPack)
  endif()
endif()
