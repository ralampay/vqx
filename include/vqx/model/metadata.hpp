#pragma once

#include <map>
#include <optional>
#include <string>

namespace vqx::model {
  struct Metadata {
    std::string schema_version;
    std::optional<std::string> libreyolo_version;
    std::string model_family;
    std::string size;
    std::string task;
    int nc{};
    std::map<int, std::string> names;
    int imgsz{};
  };
}
