#pragma once

#include <filesystem>

#include "vqx/model/metadata.hpp"

namespace vqx::model {
  bool is_valid(const std::filesystem::path& path);
  bool is_valid(const Metadata& metadata);
}
