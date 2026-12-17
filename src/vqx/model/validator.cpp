#include "vqx/model/validator.hpp"

namespace vqx::model {
  namespace {
    constexpr std::string_view SUPPORTED_SCHEMA_VERSION = "1.0";
  }

  bool is_valid(const std::filesystem::path& path) {
    return std::filesystem::is_regular_file(path);
  }

  bool is_valid(const Metadata& metadata) {
    if(metadata.schema_version != SUPPORTED_SCHEMA_VERSION) {
      return false;
    }

    return metadata.nc > 0 && metadata.names.size() == static_cast<std::size_t>(metadata.nc);
  }
}
