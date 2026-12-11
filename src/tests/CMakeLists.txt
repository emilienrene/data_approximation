add_library(test_support STATIC test_support.cc test_dataset.cc)
target_link_libraries(test_support PUBLIC approximation)
if(MSVC)
    target_compile_options(test_support PUBLIC /UNDEBUG)
else()
    target_compile_options(test_support PUBLIC -UNDEBUG)
endif()

function(add_project_suite name)
    add_executable(${name}_tests ${ARGN})
    target_link_libraries(${name}_tests PRIVATE test_support)
    add_test(NAME ${name}_tests COMMAND ${name}_tests)
endfunction()

add_project_suite(basis
    ../basis/tests/main.cc
    ../basis/tests/barycentric_basis_test.cc
    ../basis/tests/basis_test.cc
    ../basis/tests/cubic_splines_basis_test.cc
    ../basis/tests/lagrange_basis_test.cc
)
add_project_suite(data_set
    ../data_set/tests/main.cc
    ../data_set/tests/disk_data_set_test.cc
    ../data_set/tests/ram_data_set_test.cc
)
add_project_suite(export
    ../export/tests/main.cc
    ../export/tests/dump_test.cc
)
add_project_suite(interpolator
    ../interpolator/tests/main.cc
    ../interpolator/tests/barycentric_test.cc
    ../interpolator/tests/cubic_splines_test.cc
    ../interpolator/tests/interpolator_test.cc
    ../interpolator/tests/lagrange_test.cc
)
add_project_suite(record_parser
    ../record_parser/tests/main.cc
    ../record_parser/tests/binary_parser_test.cc
    ../record_parser/tests/c_s_v_parser_test.cc
    ../record_parser/tests/white_space_parser_test.cc
)
add_project_suite(streamable
    ../streamable/tests/main.cc
    ../streamable/tests/spline_coefficients_test.cc
)
add_project_suite(loader
    main.cc
    data_loader_test.cc
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME cli_pipeline COMMAND "${Python3_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/cli_test.py" $<TARGET_FILE:main>)
