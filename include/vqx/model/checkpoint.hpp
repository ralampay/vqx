#pragma once

#include <filesystem>

namespace vqx::model {
  bool is_checkpoint(const std::filesystem::path& path);
}
