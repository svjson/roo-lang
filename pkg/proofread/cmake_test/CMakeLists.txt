enable_testing()

set(PROOFREAD_TEST_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/../test/assets")
set(PROOFREAD_TEST_PACKAGE "${ROO_PACKAGE_STAGE_DIR}/proofread")

add_test(
  NAME proofread_cli_checks_single_roo_file
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          ${PROOFREAD_TEST_ASSETS}/valid/sample.roo
)

add_test(
  NAME proofread_cli_checks_globbed_roo_and_edn_files
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          "${PROOFREAD_TEST_ASSETS}/valid/*"
)

add_test(
  NAME proofread_cli_checks_directory_recursively
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          ${PROOFREAD_TEST_ASSETS}/directory
)
set_tests_properties(
  proofread_cli_checks_directory_recursively
  PROPERTIES
    PASS_REGULAR_EXPRESSION "proofread: 3 files, 0 warnings, 0 errors"
)

add_test(
  NAME proofread_cli_checks_package_root_sources
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          ${PROOFREAD_TEST_ASSETS}/package-root
)
set_tests_properties(
  proofread_cli_checks_package_root_sources
  PROPERTIES
    PASS_REGULAR_EXPRESSION "proofread: 2 files, 0 warnings, 0 errors"
)

add_test(
  NAME proofread_cli_checks_package_root_load_roots_dot
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          ${PROOFREAD_TEST_ASSETS}/load-roots-dot
)
set_tests_properties(
  proofread_cli_checks_package_root_load_roots_dot
  PROPERTIES
    PASS_REGULAR_EXPRESSION "proofread: 3 files, 0 warnings, 0 errors"
)

add_test(
  NAME proofread_cli_rejects_invalid_file
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          ${PROOFREAD_TEST_ASSETS}/invalid/broken.roo
)
set_tests_properties(proofread_cli_rejects_invalid_file PROPERTIES WILL_FAIL TRUE)

add_test(
  NAME proofread_cli_rejects_invalid_directory
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          ${PROOFREAD_TEST_ASSETS}/invalid
)
set_tests_properties(proofread_cli_rejects_invalid_directory PROPERTIES WILL_FAIL TRUE)

add_test(
  NAME proofread_cli_allows_style_warnings
  COMMAND $<TARGET_FILE:roo_cli>
          ${PROOFREAD_TEST_PACKAGE}
          ${PROOFREAD_TEST_ASSETS}/style/redundant-do.roo
)

add_test(
  NAME proofread_cli_checks_stdin_with_logical_filename
  COMMAND ${CMAKE_COMMAND}
          -DROO=$<TARGET_FILE:roo_cli>
          -DPROOFREAD_PACKAGE=${PROOFREAD_TEST_PACKAGE}
          -DLOGICAL_PATH=${PROOFREAD_TEST_ASSETS}/valid/sample.roo
          -DINPUT_PATH=${PROOFREAD_TEST_ASSETS}/style/redundant-do.roo
          -P ${CMAKE_CURRENT_SOURCE_DIR}/run-stdin-check.cmake
)

add_test(
  NAME proofread_cli_fixes_stdin_without_mixing_report_output
  COMMAND ${CMAKE_COMMAND}
          -DROO=$<TARGET_FILE:roo_cli>
          -DPROOFREAD_PACKAGE=${PROOFREAD_TEST_PACKAGE}
          -DLOGICAL_PATH=${PROOFREAD_TEST_ASSETS}/fixup/stdin.roo
          -DINPUT_PATH=${PROOFREAD_TEST_ASSETS}/fixup/use-head.txt
          -P ${CMAKE_CURRENT_SOURCE_DIR}/run-stdin-fixup.cmake
)

add_test(
  NAME proofread_cli_fixes_file_in_place
  COMMAND ${CMAKE_COMMAND}
          -DROO=$<TARGET_FILE:roo_cli>
          -DPROOFREAD_PACKAGE=${PROOFREAD_TEST_PACKAGE}
          -DINPUT_PATH=${PROOFREAD_TEST_ASSETS}/fixup/use-head.txt
          -DOUTPUT_PATH=${CMAKE_CURRENT_BINARY_DIR}/fixup-use-head.roo
          -P ${CMAKE_CURRENT_SOURCE_DIR}/run-file-fixup.cmake
)

add_test(
  NAME proofread_rule_tests
  COMMAND $<TARGET_FILE:roo_cli> proof
)
set_tests_properties(
  proofread_rule_tests
  PROPERTIES
    WORKING_DIRECTORY "${PROOFREAD_TEST_PACKAGE}/test"
)
