#include "vqx/model/validator.hpp"

namespace vqx::model {
  bool is_valid(const std::filesystem::path& path) {
    return std::filesystem::is_regular_file(path);
  }

  bool is_valid(const Metadata& metadata) {
    return metadata.nc > 0 && metadata.names.size() == static_cast<std::size_t>(metadata.nc);
  }
}
