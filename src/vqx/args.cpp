#include "vqx/args.hpp"

namespace vqx {
  Config parse_args(int argc, char* argv[]) {
    Config config;

    for (int i = 1; i + 1 < argc; i += 2) {
      std::string arg = argv[i];

      if (arg == "--mode") {
        config.mode = argv[i + 1];
      } else if (arg == "--model") {
        config.model = argv[i + 1];
      }
    }

    return config;
  }
}
