#include <iostream>

#include "vqx/commands/evaluate.hpp"
#include "vqx/model/validator.hpp"
#include "vqx/model/checkpoint.hpp"

namespace vqx::commands {
  int evaluate(Config& config) {
    if(!model::is_valid(config.model)) {
      std::cerr << "Invalid model: " << config.model << '\n';

      return 1;
    }

    if (!model::is_checkpoint(config.model)) {
      std::cerr << "Invalid PyTorch checkpoint: "
                << config.model << '\n';

      return 1;
    }

    return 0;
  }
}
