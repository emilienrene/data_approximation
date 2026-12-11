cmake_minimum_required(VERSION 3.20)
project(data_approximation LANGUAGES CXX)

find_package(Eigen3 3.3 REQUIRED NO_MODULE)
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
target_link_libraries(approximation PUBLIC Eigen3::Eigen)
target_compile_features(approximation PUBLIC cxx_std_17)
set_target_properties(approximation PROPERTIES CXX_EXTENSIONS OFF)
add_executable(main app/main.cc)
target_link_libraries(main PRIVATE approximation)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(src/tests)
endif()

find_package(Doxygen QUIET COMPONENTS doxygen dot)
if(Doxygen_FOUND)
    set(DOXYGEN_PROJECT_NAME "Data approximation")
    set(DOXYGEN_PROJECT_BRIEF "MATH-458 interpolation pipeline")
    set(DOXYGEN_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/docs")
    set(DOXYGEN_USE_MDFILE_AS_MAINPAGE README.md)
    set(DOXYGEN_FILE_PATTERNS *.hh *.cc *.md)
    set(DOXYGEN_RECURSIVE YES)
    set(DOXYGEN_EXTRACT_PRIVATE YES)
    set(DOXYGEN_EXTRACT_STATIC YES)
    set(DOXYGEN_JAVADOC_AUTOBRIEF YES)
    set(DOXYGEN_SOURCE_BROWSER YES)
    set(DOXYGEN_REFERENCES_RELATION YES)
    set(DOXYGEN_REFERENCED_BY_RELATION YES)
    set(DOXYGEN_CALL_GRAPH YES)
    set(DOXYGEN_CALLER_GRAPH YES)
    set(DOXYGEN_EXTRACT_ALL YES)
    set(DOXYGEN_EXCLUDE_PATTERNS */tests/*)
    set(DOXYGEN_GENERATE_LATEX NO)
    set(DOXYGEN_QUIET YES)
    set(DOXYGEN_WARN_AS_ERROR YES)

    set(DOXYGEN_HAVE_DOT YES)
    set(DOXYGEN_DOT_IMAGE_FORMAT svg)
    set(DOXYGEN_CLASS_GRAPH YES)
    set(DOXYGEN_GRAPHICAL_HIERARCHY YES)
    doxygen_add_docs(docs ALL README.md docs/design-notes.md include src app
        COMMENT "Generating the interpolation API reference")
endif()
