# Runs RUNNER on MODULE, and fails unless it exits with 0 and prints exactly
# what's in EXPECTED
execute_process(COMMAND ${RUNNER} ${MODULE}
    OUTPUT_VARIABLE _output ERROR_VARIABLE _output RESULT_VARIABLE _status)
file(READ ${EXPECTED} _expected)
if(NOT _status EQUAL 0)
    message(FATAL_ERROR "exited with ${_status}:\n${_output}")
endif()
if(NOT _output STREQUAL _expected)
    message(FATAL_ERROR "printed:\n${_output}\nnot:\n${_expected}")
endif()
message(STATUS "printed what's expected:\n${_output}")
