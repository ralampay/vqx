#include <gtest/gtest.h>
#include "vqx/model/validator.hpp"

TEST(ModelValidator, RejectsInvalidModel) {
  EXPECT_FALSE(vqx::model::is_valid("nonexistent.pt"));
}
