cmake_minimum_required(VERSION 3.10)
project(basis_tests LANGUAGES CXX)

enable_testing()
get_filename_component(SRC "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

add_executable(basis_tests
    main.cpp
    basis_test.cc
    lagrange_basis_test.cc
    cubic_splines_basis_test.cc
    barycentric_basis_test.cc
    ${SRC}/tests/test_support.cc
    ${SRC}/tests/test_dataset.cc
    ${SRC}/types/data_point.cc
    ${SRC}/types/interval.cc
    ${SRC}/data_set/data_set.cc
    ${SRC}/basis/basis.cc
    ${SRC}/basis/lagrange_basis.cc
    ${SRC}/basis/barycentric_basis.cc
    ${SRC}/basis/cubic_splines_basis.cc
)
target_include_directories(basis_tests PRIVATE "${SRC}/../include")
target_compile_features(basis_tests PRIVATE cxx_std_17)
set_target_properties(basis_tests PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(basis_tests PRIVATE /UNDEBUG)
else()
    target_compile_options(basis_tests PRIVATE -UNDEBUG)
endif()

add_test(NAME BasisTest.reference_and_dispatch COMMAND basis_tests BasisTest.reference_and_dispatch)
add_test(NAME BasisTest.virtual_destruction COMMAND basis_tests BasisTest.virtual_destruction)
add_test(NAME LagrangeBasisTest.endpoints COMMAND basis_tests LagrangeBasisTest.endpoints)
add_test(NAME LagrangeBasisTest.interior_weights COMMAND basis_tests LagrangeBasisTest.interior_weights)
add_test(NAME LagrangeBasisTest.changing_intervals COMMAND basis_tests LagrangeBasisTest.changing_intervals)
add_test(NAME BarycentricBasisTest.cardinal_nodes COMMAND basis_tests BarycentricBasisTest.cardinal_nodes)
add_test(NAME BarycentricBasisTest.nonuniform_weights COMMAND basis_tests BarycentricBasisTest.nonuniform_weights)
add_test(NAME BarycentricBasisTest.full_dataset COMMAND basis_tests BarycentricBasisTest.full_dataset)
add_test(NAME BarycentricBasisTest.two_nodes COMMAND basis_tests BarycentricBasisTest.two_nodes)
add_test(NAME CubicSplinesBasisTest.shifted_powers COMMAND basis_tests CubicSplinesBasisTest.shifted_powers)
add_test(NAME CubicSplinesBasisTest.changing_intervals COMMAND basis_tests CubicSplinesBasisTest.changing_intervals)
