# Exercise the executable with unsorted input and both storage decisions.
string(RANDOM suffix)
set(input "${CMAKE_CURRENT_BINARY_DIR}/cli-${suffix}/points.csv")
get_filename_component(directory "${input}" DIRECTORY)
file(MAKE_DIRECTORY "${directory}")
file(WRITE "${input}" "2,4\n0,0\n3,9\n1,1\n")

function(check expected)
    execute_process(COMMAND "${program}" "${input}" ${ARGN}
        RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error)
    if(NOT status EQUAL 0 OR NOT output STREQUAL expected)
        message(FATAL_ERROR "Arguments ${ARGN} returned ${status}: ${output} ${error}")
    endif()
endfunction()

check("1,1\n2,4\n" --range 1 2 --step 2)
check("0.25,0.15625\n" --method clamped --range 0 1 --at 0.25 --capacity 1 --chunk 1)
check("1.5,2.25\n" --method not-a-knot --at 1.5 --capacity 1 --chunk 1)
# Both polynomial methods reproduce x^2 halfway between two knots.
check("1.5,2.25\n" --method lagrange --at 1.5)
execute_process(COMMAND "${program}" "${input}" --method barycentric --at 1.5
    RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error)
string(STRIP "${output}" output)
if(NOT status EQUAL 0 OR NOT output MATCHES "^1[.]5,([-+0-9.eE]+)$")
    message(FATAL_ERROR "Invalid barycentric output: ${output} ${error}")
endif()
set(value "${CMAKE_MATCH_1}")
if(value LESS 2.24999999999 OR value GREATER 2.25000000001)
    message(FATAL_ERROR "Barycentric value outside numerical tolerance: ${value}")
endif()
check("2,4\n" --method barycentric --at 2)
foreach(method lagrange barycentric)
    execute_process(COMMAND "${program}" "${input}" --method ${method} --capacity 2
        RESULT_VARIABLE status ERROR_VARIABLE error)
    if(status EQUAL 0 OR NOT error MATCHES "exceed RAM capacity")
        message(FATAL_ERROR "Expected RAM limit for ${method}: ${error}")
    endif()
endforeach()
# Interactive answers go to stdin, and prompts must stay out of the CSV.
set(answers "${directory}/answers.txt")
file(WRITE "${answers}" "${input}\n\nunknown\nclamped\n0 1\n1\n1\n\nvalues\n0.25\n\n")
execute_process(COMMAND "${program}" INPUT_FILE "${answers}"
    RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE prompts)
file(READ "${directory}/points.values.csv" values)
if(NOT status EQUAL 0 OR NOT output STREQUAL "" OR NOT values STREQUAL "0.25,0.15625\n" OR NOT prompts MATCHES "Choose natural")
    message(FATAL_ERROR "Guided setup failed: ${status} ${output} ${prompts}")
endif()
file(WRITE "${answers}" "\nlagrange\n\n\n\nvalues\n\n2\n\n")
execute_process(COMMAND "${program}" --interactive "${input}" INPUT_FILE "${answers}"
    RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE prompts)
file(READ "${directory}/points.values.csv" values)
if(NOT status EQUAL 0 OR NOT output STREQUAL "" OR NOT values STREQUAL "0,0\n2,4\n3,9\n" OR prompts MATCHES "Spline chunk")
    message(FATAL_ERROR "Guided range sampling failed: ${status} ${output} ${prompts}")
endif()
file(WRITE "${answers}" "")
execute_process(COMMAND "${program}" --interactive INPUT_FILE "${answers}"
    RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE prompts)
if(status EQUAL 0 OR NOT prompts MATCHES "Input ended" OR NOT output STREQUAL "")
    message(FATAL_ERROR "Expected guided setup to stop on EOF")
endif()
function(check_file expected path)
    check("" ${ARGN})
    file(READ "${path}" actual)
    if(NOT actual STREQUAL expected)
        message(FATAL_ERROR "Unexpected contents of ${path}: ${actual}")
    endif()
endfunction()
check_file("1.5,2.25\n" "${directory}/custom.csv" --method lagrange --at 1.5 --output csv --output-file "${directory}/custom.csv")
set(coeff "${directory}/points.coefficients.csv")
foreach(capacity 1 8)
    check_file("x_left,x_right,a,b,c,d\n0,1,0,0,3,-2\n" "${coeff}"
        --dump --method clamped --range 0 1 --capacity ${capacity} --chunk 1)
endforeach()
check_file("x,coefficient\n0,0\n1,1\n" "${coeff}" --output coefficients --method lagrange --range 0 1)
check_file("x,coefficient,weight_sign,log_abs_weight\n0,0,1,0\n1,1,-1,0\n" "${coeff}"
    --output coefficients --method barycentric --range 0 1)
# An export may not publish over the loader's sorted sidecar.
set(conflict "${input}.sorted.98765.bin")
execute_process(COMMAND "${program}" "${input}" --output-file "${conflict}"
    RESULT_VARIABLE status ERROR_VARIABLE error)
if(status EQUAL 0 OR EXISTS "${conflict}" OR NOT error MATCHES "sorted binary sidecar")
    message(FATAL_ERROR "Expected sidecar conflict: ${status} ${error}")
endif()

# Failure after disk fitting must preserve the destination and remove all scratch.
set(failed_output "${directory}/existing.csv")
file(WRITE "${failed_output}" "previous output\n")
execute_process(COMMAND "${CMAKE_COMMAND}" -E env
    "TMPDIR=${directory}" "TMP=${directory}" "TEMP=${directory}"
    "${program}" "${input}" --capacity 1 --chunk 1 --at 8 --output-file "${failed_output}"
    RESULT_VARIABLE status ERROR_VARIABLE error)
file(READ "${failed_output}" previous)
file(GLOB scratch "${directory}/.approx-*")
if(status EQUAL 0 OR NOT error MATCHES "Query outside" OR
   NOT previous STREQUAL "previous output\n" OR scratch)
    message(FATAL_ERROR "Failed fit/export left unexpected output: ${status} ${error} ${scratch}")
endif()

find_program(gnuplot gnuplot)
if(gnuplot)
    foreach(plot_options IN ITEMS "--capacity;2;--chunk;1;--step;0.125" "--at;1.5" "--at;2")
        execute_process(COMMAND "${program}" "${input}" --plot ${plot_options}
            RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error)
        file(READ "${directory}/points.svg" svg)
        if(NOT status EQUAL 0 OR NOT output STREQUAL "" OR NOT svg MATCHES "<svg" OR NOT svg MATCHES "</svg>"
           OR NOT svg MATCHES "Interpolation")
            message(FATAL_ERROR "Plot ${plot_options} failed: ${error}")
        endif()
        if(NOT plot_options STREQUAL "--at;1.5" AND NOT svg MATCHES "Samples")
            message(FATAL_ERROR "Missing original sample series")
        endif()
    endforeach()
endif()
foreach(mode ram disk auto)
    foreach(chunk 1 3 4)
        check("1.5,2.25\n" --storage ${mode} --method not-a-knot --at 1.5 --chunk ${chunk})
    endforeach()
endforeach()
execute_process(COMMAND "${program}" "${input}" --storage disk --method lagrange
    RESULT_VARIABLE status ERROR_VARIABLE error)
if(status EQUAL 0 OR NOT error MATCHES "only for cubic splines")
    message(FATAL_ERROR "Expected disk polynomial rejection: ${error}")
endif()
file(REMOVE_RECURSE "${directory}")
