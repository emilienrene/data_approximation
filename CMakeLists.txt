cmake_minimum_required(VERSION 3.10)
project(data_approximation LANGUAGES CXX)

add_executable(main
    app/main.cc
    src/types/data_point.cc
    src/types/interval.cc
    src/streamable/streamable.cc
    src/streamable/spline_coefficients.cc
    src/streamable/temporary_directory.cc
    src/data_set/data_set.cc
    src/data_set/disk_data_set.cc
    src/data_set/r_a_m_data_set.cc
    src/point_parser/point_parser.cc
    src/point_parser/c_s_v_parser.cc
    src/point_parser/white_space_parser.cc
    src/point_parser/binary_parser.cc
    src/data_loader.cc
    src/interpolator/interpolator.cc
    src/interpolator/lagrange.cc
    src/interpolator/barycentric.cc
    src/interpolator/cubic_splines/cubic_splines.cc
    src/interpolator/cubic_splines/streamable_cubic_splines.cc
    src/basis/basis.cc
    src/basis/lagrange_basis.cc
    src/basis/barycentric_basis.cc
    src/basis/cubic_splines_basis.cc
    src/pipeline.cc
    src/export/export.cc
    src/export/dump.cc
    src/export/c_s_v_dump.cc
    src/export/visualizer/visualizer.cc
    src/export/visualizer/g_n_u_plot.cc
)

target_include_directories(main PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_compile_features(main PRIVATE cxx_std_17)
set_target_properties(main PROPERTIES CXX_EXTENSIONS OFF)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(src/tests)
    get_target_property(application_sources main SOURCES)
    list(REMOVE_ITEM application_sources app/main.cc)
    add_executable(spline_selection_test src/tests/spline_selection_test.cpp
        src/tests/test_support.cc ${application_sources})
    target_include_directories(spline_selection_test PRIVATE include)
    target_compile_features(spline_selection_test PRIVATE cxx_std_17)
    if(MSVC)
        target_compile_options(spline_selection_test PRIVATE /UNDEBUG)
    else()
        target_compile_options(spline_selection_test PRIVATE -UNDEBUG)
    endif()
    add_test(NAME spline_selection_test COMMAND spline_selection_test)
    add_test(NAME cli_pipeline COMMAND ${CMAKE_COMMAND}
        -Dprogram=$<TARGET_FILE:main> -P ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/cli_test.cmake)
endif()

# Build the oral-exam reference independently of the executable and tests.
find_package(Doxygen QUIET COMPONENTS doxygen)
if(Doxygen_FOUND)
    set(DOXYGEN_PROJECT_NAME "Data approximation")
    set(DOXYGEN_PROJECT_BRIEF "MATH-458 interpolation pipeline")
    set(DOXYGEN_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/docs")
    set(DOXYGEN_USE_MDFILE_AS_MAINPAGE README.md)
    set(DOXYGEN_FILE_PATTERNS *.hh *.cc *.md)
    set(DOXYGEN_RECURSIVE YES)
    set(DOXYGEN_EXCLUDE_PATTERNS */tests/* */tests.cpp)
    set(DOXYGEN_JAVADOC_AUTOBRIEF YES)
    set(DOXYGEN_SOURCE_BROWSER YES)
    set(DOXYGEN_GENERATE_LATEX NO)
    set(DOXYGEN_QUIET YES)
    set(DOXYGEN_WARN_AS_ERROR YES)

    doxygen_add_docs(docs README.md app src include
        COMMENT "Generating the interpolation API reference")
endif()
