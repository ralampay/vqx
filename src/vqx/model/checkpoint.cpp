#include <caffe2/serialize/inline_container.h>

#include "vqx/model/checkpoint.hpp"

namespace vqx::model {
  bool is_checkpoint(const std::filesystem::path& path) {
    try {
      caffe2::serialize::PyTorchStreamReader reader(
        path.string()
      );

      return reader.hasRecord("data.pkl") &&
              reader.hasRecord("data/0");
    } catch (const c10::Error&) {
      return false;
    }
  }
}
