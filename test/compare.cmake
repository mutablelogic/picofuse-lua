# Runs RUNNER on SCRIPT and its ARGS (a list), in DIR, and fails unless it exits with STATUS and prints exactly
# what's in EXPECTED
execute_process(COMMAND ${RUNNER} ${SCRIPT} ${ARGS} WORKING_DIRECTORY ${DIR}
    OUTPUT_VARIABLE _output ERROR_VARIABLE _output RESULT_VARIABLE _status)
file(READ ${EXPECTED} _expected)
if(NOT _status EQUAL STATUS)
    message(FATAL_ERROR "exited with ${_status}, not ${STATUS}:\n${_output}")
endif()
if(NOT _output STREQUAL _expected)
    message(FATAL_ERROR "printed:\n${_output}\nnot:\n${_expected}")
endif()
message(STATUS "printed what's expected:\n${_output}")
