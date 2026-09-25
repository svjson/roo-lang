if(NOT DEFINED ROO OR NOT DEFINED PROOFREAD_PACKAGE OR
   NOT DEFINED LOGICAL_PATH OR NOT DEFINED INPUT_PATH)
  message(FATAL_ERROR "Missing stdin fixup test arguments")
endif()

execute_process(
  COMMAND "${ROO}" "${PROOFREAD_PACKAGE}"
          fixup --include-rule use-head --stdin-filename "${LOGICAL_PATH}"
  INPUT_FILE "${INPUT_PATH}"
  OUTPUT_VARIABLE output
  ERROR_VARIABLE error_output
  RESULT_VARIABLE result
)

if(NOT result EQUAL 0)
  message(FATAL_ERROR "proofread stdin fixup failed:\n${output}\n${error_output}")
endif()

if(NOT output STREQUAL "(head items)\n")
  message(FATAL_ERROR "proofread wrote non-source output to stdout:\n${output}")
endif()

string(FIND "${error_output}" "RESOLVED" resolved_index)
if(resolved_index EQUAL -1)
  message(FATAL_ERROR "proofread did not report the resolved diagnostic:\n${error_output}")
endif()

string(FIND "${error_output}" "proofread: 1 file, 1 fixed, 0 warnings, 0 errors"
       summary_index)
if(summary_index EQUAL -1)
  message(FATAL_ERROR "proofread did not report the fixup summary:\n${error_output}")
endif()
