add_test(
  NAME evaluate_rejects_nonexistent_model
  COMMAND vqx --mode evaluate --model nonexistent.pt
)

set_tests_properties(
  evaluate_rejects_nonexistent_model
  PROPERTIES WILL_FAIL TRUE
)
