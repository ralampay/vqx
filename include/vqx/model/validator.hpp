#pragma once

#include <filesystem>

namespace vqx::model {
  bool is_valid(const std::filesystem::path& path);
}
