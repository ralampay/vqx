#include <iostream>
#include "vqx/args.hpp"

int main(int argc, char *argv[]) {
  auto config = vqx::parse_args(argc, argv);

  if (config.mode == "evaluate") {
    return 0;
  } else if (config.mode == "video") {
    return 0;
  }

  return 1;
}
