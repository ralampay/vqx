# Add subdirectories
add_subdirectory(unit)
add_subdirectory(integration)

# Valid commands
add_test(
  NAME mode_video
  COMMAND vqx --mode video --model model.pt
)

add_test(
  NAME mode_live
  COMMAND vqx --mode live --model model.pt
)

add_test(
  NAME mode_evaluate_with_model
  COMMAND vqx --mode evaluate --model model.pt
)

# Invalid commands

add_test(
  NAME mode_evaluate_without_model
  COMMAND vqx --mode evaluate
)

add_test(
  NAME mode_video_without_model
  COMMAND vqx --mode video
)

add_test(
  NAME mode_live_without_model
  COMMAND vqx --mode live
)

add_test(
  NAME mode_invalid
  COMMAND vqx --mode invalid
)

add_test(
  NAME mode_missing_value
  COMMAND vqx --mode
)

add_test(
  NAME mode_missing
  COMMAND vqx
)

add_test(
  NAME model_missing_value
  COMMAND vqx --mode video --model
)

# These commands are expected to fail
set_tests_properties(
  mode_video_without_model
  mode_live_without_model
  mode_evaluate_without_model
  mode_invalid
  mode_missing_value
  mode_missing
  model_missing_value
  PROPERTIES WILL_FAIL TRUE
)
