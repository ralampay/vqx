#include <iostream>
#include "vqx/args.hpp"
#include "vqx/model/validator.hpp"
#include "vqx/commands/evaluate.cpp"

int main(int argc, char *argv[]) {
  auto config = vqx::parse_args(argc, argv);

  if (config.model.empty()) {
    std::cerr << "Model is required" << '\n';
    return 1;
  }

  if (config.mode == "evaluate") {
    return vqx::commands::evaluate(config);
  } else if (config.mode == "video") {
    return 0;
  } else if (config.mode == "live") {
    return 0;
  }

  return 1;
}
