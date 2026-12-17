add_executable(vqx_unit_tests
  model/test_validator.cpp
  model/test_metadata.cpp
)

target_link_libraries(vqx_unit_tests PRIVATE
  vqx_core
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(vqx_unit_tests)
