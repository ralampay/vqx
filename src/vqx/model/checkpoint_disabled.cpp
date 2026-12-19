#include "vqx/model/checkpoint.hpp"

namespace vqx::model {
  bool is_checkpoint(const std::filesystem::path&) {
    return false;
  }
}
