#include "vqx/model/validator.hpp"

namespace vqx::model {
  bool is_valid(const std::filesystem::path& path) {
    return std::filesystem::is_regular_file(path);
  }
}
