#pragma once

#include <string>

namespace vqx {
  struct Config {
    std::string mode;
    std::string model;
  };

  Config parse_args(int argc, char* argv[]);
}
