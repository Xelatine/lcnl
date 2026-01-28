cmake_minimum_required(VERSION 3.10)

# Configuration des tests
enable_testing()

# Trouver Google Test
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    message(STATUS "Google Test non trouvé. Installation via FetchContent...")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1
    )
    FetchContent_MakeAvailable(googletest)
endif()

# Inclure les headers du projet principal
include_directories(${CMAKE_SOURCE_DIR}/include)

# Tests unitaires
file(GLOB UNIT_TEST_SOURCES "unit/*.cpp")
foreach(test_source ${UNIT_TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_link_libraries(${test_name} 
        GTest::gtest_main
        ${GTK3_LIBRARIES}
        ${JSON_GLIB_LIBRARIES}
    )
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# Tests d'intégration
file(GLOB INTEGRATION_TEST_SOURCES "integration/*.cpp")
foreach(test_source ${INTEGRATION_TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_link_libraries(${test_name} 
        GTest::gtest_main
        ${GTK3_LIBRARIES}
        ${JSON_GLIB_LIBRARIES}
    )
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# Rapport de couverture (optionnel)
option(CODE_COVERAGE "Enable coverage reporting" OFF)
if(CODE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    link_libraries(--coverage)
endif()
