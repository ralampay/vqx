#include <iostream>
#include "vqx/args.hpp"

int main(int argc, char *argv[]) {
  auto config = vqx::parse_args(argc, argv);

  if (config.mode == "evaluate") {
    if (!config.model.empty()) {
      return 0;
    }

    return 1;
  } else if (config.mode == "video") {
    if (!config.model.empty()) {
      return 0;
    }

    return 1;
  } else if (config.mode == "live") {
    if (!config.model.empty()) {
      return 0;
    }

    return 1;
  }

  return 1;
}
