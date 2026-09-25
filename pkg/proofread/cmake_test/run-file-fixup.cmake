if(NOT DEFINED ROO OR NOT DEFINED PROOFREAD_PACKAGE OR
   NOT DEFINED INPUT_PATH OR NOT DEFINED OUTPUT_PATH)
  message(FATAL_ERROR "Missing file fixup test arguments")
endif()

file(COPY_FILE "${INPUT_PATH}" "${OUTPUT_PATH}")

execute_process(
  COMMAND "${ROO}" "${PROOFREAD_PACKAGE}"
          fixup --include-rule use-head "${OUTPUT_PATH}"
  OUTPUT_VARIABLE output
  ERROR_VARIABLE error_output
  RESULT_VARIABLE result
)

if(NOT result EQUAL 0)
  message(FATAL_ERROR "proofread file fixup failed:\n${output}\n${error_output}")
endif()

file(READ "${OUTPUT_PATH}" source)
if(NOT source STREQUAL "(head items)\n")
  message(FATAL_ERROR "proofread did not write the fixed source:\n${source}")
endif()

string(FIND "${output}" "RESOLVED" resolved_index)
if(resolved_index EQUAL -1)
  message(FATAL_ERROR "proofread did not report the resolved diagnostic:\n${output}")
endif()

string(FIND "${output}" "proofread: 1 file, 1 fixed, 0 warnings, 0 errors"
       summary_index)
if(summary_index EQUAL -1)
  message(FATAL_ERROR "proofread did not report the fixup summary:\n${output}")
endif()
