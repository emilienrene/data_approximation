cmake_minimum_required(VERSION 3.20)
project(data_approximation LANGUAGES CXX)

include_directories("${PROJECT_SOURCE_DIR}/include" "${PROJECT_SOURCE_DIR}/src")

add_library(approximation STATIC
    src/types/interval.cc
    src/streamable/streamable.cc
    src/streamable/spline_coefficients.cc
    src/streamable/temporary_directory.cc
    src/data_set/data_set.cc
    src/data_set/disk_data_set.cc
    src/data_set/r_a_m_data_set.cc
    src/data_loader.cc
    src/interpolator/interpolator.cc
    src/interpolator/lagrange.cc
    src/interpolator/barycentric.cc
    src/interpolator/cubic_splines/cubic_splines.cc
    src/basis/basis.cc
    src/basis/lagrange_basis.cc
    src/basis/barycentric_basis.cc
    src/basis/cubic_splines_basis.cc
    src/pipeline.cc
    src/export/export.cc
    src/export/dump.cc
    src/export/visualizer/visualizer.cc
    src/export/visualizer/g_n_u_plot.cc
)
target_compile_features(approximation PUBLIC cxx_std_17)
set_target_properties(approximation PROPERTIES CXX_EXTENSIONS OFF)
add_executable(main app/main.cc)
target_link_libraries(main PRIVATE approximation)

include(CTest)
if(BUILD_TESTING)
    add_library(test_support STATIC src/tests/test_support.cc src/tests/test_dataset.cc)
    target_link_libraries(test_support PUBLIC approximation)
    if(MSVC)
        target_compile_options(test_support PUBLIC /UNDEBUG)
    else()
        target_compile_options(test_support PUBLIC -UNDEBUG)
    endif()

    foreach(module basis interpolator data_set record_parser streamable export)
        file(GLOB sources CONFIGURE_DEPENDS "src/${module}/tests/*.cc")
        add_executable(${module}_tests ${sources})
        target_link_libraries(${module}_tests PRIVATE test_support)
        add_test(NAME ${module}_tests COMMAND ${module}_tests)
    endforeach()
    add_executable(data_loader_tests src/tests/main.cc src/tests/data_loader_test.cc)
    target_link_libraries(data_loader_tests PRIVATE test_support)
    add_test(NAME data_loader_tests COMMAND data_loader_tests)

    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    add_test(NAME cli_tests COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/cli_test.py $<TARGET_FILE:main>)
endif()

# Build the oral-exam reference independently of the executable and tests.
find_package(Doxygen QUIET COMPONENTS doxygen OPTIONAL_COMPONENTS dot)
if(Doxygen_FOUND)
    set(DOXYGEN_PROJECT_NAME "Data approximation")
    set(DOXYGEN_PROJECT_BRIEF "MATH-458 interpolation pipeline")
    set(DOXYGEN_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/docs")
    set(DOXYGEN_USE_MDFILE_AS_MAINPAGE README.md)
    set(DOXYGEN_FILE_PATTERNS *.hh *.md)
    set(DOXYGEN_RECURSIVE YES)
    set(DOXYGEN_EXTRACT_PRIVATE YES)
    set(DOXYGEN_EXTRACT_STATIC YES)
    set(DOXYGEN_JAVADOC_AUTOBRIEF YES)
    set(DOXYGEN_SOURCE_BROWSER YES)
    set(DOXYGEN_GENERATE_LATEX NO)
    set(DOXYGEN_QUIET YES)
    set(DOXYGEN_WARN_AS_ERROR YES)

    if(DOXYGEN_DOT_FOUND)
        set(DOXYGEN_HAVE_DOT YES)
        set(DOXYGEN_DOT_IMAGE_FORMAT svg)
        set(DOXYGEN_CLASS_GRAPH YES)
        set(DOXYGEN_GRAPHICAL_HIERARCHY YES)
    else()
        set(DOXYGEN_HAVE_DOT NO)
        message(STATUS "Graphviz dot not found: install graphviz for graphical class hierarchies")
    endif()
    doxygen_add_docs(docs README.md docs/design-notes.md include
        COMMENT "Generating the interpolation API reference")
endif()
