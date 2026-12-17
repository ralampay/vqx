#include <iostream>

#include "vqx/commands/evaluate.hpp"
#include "vqx/model/validator.hpp"

namespace vqx::commands {
  int evaluate(Config& config) {
    if(!model::is_valid(config.model)) {
      std::cerr << "Invalid model: " << config.model << '\n';

      return 1;
    }

    return 0;
  }
}
