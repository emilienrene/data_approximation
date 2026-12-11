cmake_minimum_required(VERSION 3.10)
project(data_approximation_tests LANGUAGES CXX)
enable_testing()
get_filename_component(src "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

add_subdirectory("${src}/basis/tests" basis)
add_subdirectory("${src}/interpolator/tests" interpolator)

add_library(data_test_dependencies STATIC
    ${src}/tests/test_support.cc
    ${src}/tests/test_dataset.cc
    ${src}/data_loader.cc
    ${src}/types/data_point.cc
    ${src}/types/interval.cc
    ${src}/data_set/data_set.cc
    ${src}/data_set/disk_data_set.cc
    ${src}/data_set/r_a_m_data_set.cc
    ${src}/point_parser/binary_parser.cc
    ${src}/point_parser/c_s_v_parser.cc
    ${src}/point_parser/point_parser.cc
    ${src}/point_parser/white_space_parser.cc
    ${src}/streamable/streamable.cc
    ${src}/streamable/spline_coefficients.cc
    ${src}/streamable/temporary_directory.cc
)
target_include_directories(data_test_dependencies PUBLIC "${src}/../include")
target_compile_features(data_test_dependencies PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(data_test_dependencies PRIVATE /UNDEBUG)
else()
    target_compile_options(data_test_dependencies PRIVATE -UNDEBUG)
endif()

foreach(source IN ITEMS
    tests/data_loader_test.cpp
    export/tests/dump_test.cpp
    data_set/tests/ram_data_set_test.cpp
    data_set/tests/disk_data_set_test.cpp
    point_parser/tests/binary_parser_test.cpp
    point_parser/tests/c_s_v_parser_test.cpp
    point_parser/tests/white_space_parser_test.cpp
    point_parser/tests/binary_records_test.cpp
    streamable/tests/spline_coefficients_test.cpp
    interpolator/tests/barycentric_ram_test.cpp
    interpolator/tests/lagrange_ram_test.cpp
    interpolator/cubic_splines/tests/disk_spline_test.cpp
)
    get_filename_component(name "${source}" NAME_WE)
    add_executable(${name} "${src}/${source}")
    target_link_libraries(${name} PRIVATE data_test_dependencies)
    if(MSVC)
        target_compile_options(${name} PRIVATE /UNDEBUG)
    else()
        target_compile_options(${name} PRIVATE -UNDEBUG)
    endif()
    add_test(NAME ${name} COMMAND ${name})
endforeach()

target_sources(barycentric_ram_test PRIVATE
    ${src}/basis/basis.cc
    ${src}/basis/barycentric_basis.cc
    ${src}/interpolator/interpolator.cc
    ${src}/interpolator/barycentric.cc
)
target_sources(lagrange_ram_test PRIVATE
    ${src}/basis/basis.cc
    ${src}/basis/lagrange_basis.cc
    ${src}/interpolator/interpolator.cc
    ${src}/interpolator/lagrange.cc
)
target_sources(disk_spline_test PRIVATE
    ${src}/basis/basis.cc
    ${src}/basis/cubic_splines_basis.cc
    ${src}/interpolator/interpolator.cc
    ${src}/interpolator/cubic_splines/cubic_splines.cc
    ${src}/interpolator/cubic_splines/streamable_cubic_splines.cc
)

target_sources(dump_test PRIVATE
    ${src}/export/dump.cc
    ${src}/export/c_s_v_dump.cc
    ${src}/export/export.cc
    ${src}/interpolator/interpolator.cc
)
