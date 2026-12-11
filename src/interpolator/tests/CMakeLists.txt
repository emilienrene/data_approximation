cmake_minimum_required(VERSION 3.10)
project(interpolator_tests LANGUAGES CXX)

enable_testing()
get_filename_component(SRC "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

add_executable(interpolator_tests
    main.cpp
    lagrange_test.cc
    cubic_splines_test.cc
    barycentric_test.cc
    interpolator_test.cc
    natural_splines_test.cc
    ${SRC}/tests/test_support.cc
    ${SRC}/tests/test_dataset.cc
    ${SRC}/point_parser/point_parser.cc
    ${SRC}/point_parser/binary_parser.cc
    ${SRC}/data_set/r_a_m_data_set.cc
    ${SRC}/streamable/streamable.cc
    ${SRC}/streamable/spline_coefficients.cc
    ${SRC}/streamable/temporary_directory.cc
    ${SRC}/data_set/disk_data_set.cc
    ${SRC}/types/data_point.cc
    ${SRC}/types/interval.cc
    ${SRC}/data_set/data_set.cc
    ${SRC}/basis/basis.cc
    ${SRC}/basis/lagrange_basis.cc
    ${SRC}/basis/barycentric_basis.cc
    ${SRC}/basis/cubic_splines_basis.cc
    ${SRC}/interpolator/interpolator.cc
    ${SRC}/interpolator/lagrange.cc
    ${SRC}/interpolator/barycentric.cc
    ${SRC}/interpolator/cubic_splines/cubic_splines.cc
    ${SRC}/interpolator/cubic_splines/streamable_cubic_splines.cc
)
target_include_directories(interpolator_tests PRIVATE "${SRC}/../include")
target_compile_features(interpolator_tests PRIVATE cxx_std_17)
set_target_properties(interpolator_tests PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(interpolator_tests PRIVATE /UNDEBUG)
else()
    target_compile_options(interpolator_tests PRIVATE -UNDEBUG)
endif()

add_test(NAME InterpolatorTest.reference_and_dispatch COMMAND interpolator_tests InterpolatorTest.reference_and_dispatch)
add_test(NAME InterpolatorTest.virtual_destruction COMMAND interpolator_tests InterpolatorTest.virtual_destruction)
add_test(NAME LagrangeTest.linear_reproduction COMMAND interpolator_tests LagrangeTest.linear_reproduction)
add_test(NAME LagrangeTest.changing_coefficients COMMAND interpolator_tests LagrangeTest.changing_coefficients)
add_test(NAME BarycentricTest.polynomial_reproduction COMMAND interpolator_tests BarycentricTest.polynomial_reproduction)
add_test(NAME BarycentricTest.full_dataset COMMAND interpolator_tests BarycentricTest.full_dataset)
add_test(NAME BarycentricTest.constant_reproduction COMMAND interpolator_tests BarycentricTest.constant_reproduction)
add_test(NAME CubicSplinesTest.boundary_dispatch_and_quadratic COMMAND interpolator_tests CubicSplinesTest.boundary_dispatch_and_quadratic)
add_test(NAME CubicSplinesTest.nonzero_interval_origin COMMAND interpolator_tests CubicSplinesTest.nonzero_interval_origin)
add_test(NAME NaturalSplinesTest.full_dataset COMMAND interpolator_tests NaturalSplinesTest.full_dataset)
add_test(NAME NaturalSplinesTest.insufficient_samples COMMAND interpolator_tests NaturalSplinesTest.insufficient_samples)
add_test(NAME NaturalSplinesTest.known_curve COMMAND interpolator_tests NaturalSplinesTest.known_curve)
add_test(NAME NaturalSplinesTest.two_point_line COMMAND interpolator_tests NaturalSplinesTest.two_point_line)
add_test(NAME NaturalSplinesTest.nonuniform_affine COMMAND interpolator_tests NaturalSplinesTest.nonuniform_affine)
add_test(NAME NaturalSplinesTest.smoothness_and_natural_ends COMMAND interpolator_tests NaturalSplinesTest.smoothness_and_natural_ends)

add_test(NAME NaturalSplinesTest.query_bounds COMMAND interpolator_tests NaturalSplinesTest.query_bounds)
