add_test(
  NAME evaluate_rejects_nonexistent_model
  COMMAND vqx --mode evaluate --model nonexistent.pt
)

set_tests_properties(
  evaluate_rejects_nonexistent_model
  PROPERTIES WILL_FAIL TRUE
)

set(INVALID_MODEL_PATH
  "${CMAKE_CURRENT_BINARY_DIR}/invalid_model.pt"
)

file(WRITE "${INVALID_MODEL_PATH}"
  "This is an ordinary text file pretending to be a model."
)

add_test(
  NAME evaluate_rejects_invalid_checkpoint
  COMMAND vqx --mode evaluate --model "${INVALID_MODEL_PATH}"
)

set_tests_properties(
  evaluate_rejects_invalid_checkpoint
  PROPERTIES WILL_FAIL TRUE
)

if(NOT VQX_WITH_TORCH)
  return()
endif()

set(TEST_MODEL_PATH
  "${PROJECT_SOURCE_DIR}/tests/fixtures/valid_yolox.pt"
)

add_test(
  NAME mode_evaluate_with_model
  COMMAND vqx --mode evaluate --model "${TEST_MODEL_PATH}"
)

# Fake zip path
set(FAKE_ZIP_PATH
  "${CMAKE_CURRENT_BINARY_DIR}/fake_archive.pt"
)

file(WRITE
  "${CMAKE_CURRENT_BINARY_DIR}/dummy.txt"
  "This is an ordinary ZIP archive"
)

execute_process(
  COMMAND ${CMAKE_COMMAND} -E tar
    cf "${FAKE_ZIP_PATH}"
    --format=zip
    dummy.txt
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
  COMMAND_ERROR_IS_FATAL ANY
)

add_test(
  NAME evaluate_rejects_non_torch_archive
  COMMAND vqx --mode evaluate --model "${FAKE_ZIP_PATH}"
)

set_tests_properties(
  evaluate_rejects_non_torch_archive
  PROPERTIES WILL_FAIL TRUE
)
