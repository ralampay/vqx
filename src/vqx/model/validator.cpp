#include <algorithm>
#include <array>
#include <string_view>

#include "vqx/model/validator.hpp"

namespace vqx::model {
  namespace {
    constexpr std::string_view SUPPORTED_SCHEMA_VERSION = "1.0";

    constexpr std::array<std::string_view, 1> SUPPORTED_MODEL_FAMILIES = {
      "yolox"
    };

    constexpr std::array<std::string_view, 1> SUPPORTED_TASKS = {
      "detect"
    };
  }

  bool is_valid(const std::filesystem::path& path) {
    return std::filesystem::is_regular_file(path);
  }

  bool is_valid(const Metadata& metadata) {
    if (metadata.schema_version != SUPPORTED_SCHEMA_VERSION) {
      return false;
    }

    if (!std::ranges::contains(SUPPORTED_MODEL_FAMILIES, metadata.model_family)) {
      return false;
    }

    if (!std::ranges::contains(SUPPORTED_TASKS, metadata.task)) {
      return false;
    }

    if (metadata.size.empty()) {
      return false;
    }

    if (metadata.imgsz <= 0) {
      return false;
    }

    return metadata.nc > 0 && metadata.names.size() == static_cast<std::size_t>(metadata.nc);
  }
}
