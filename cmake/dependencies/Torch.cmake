include(FetchContent)

option(VQX_DOWNLOAD_TORCH
  "Download a prebuilt LibTorch distribution"
  ON
)

set(VQX_TORCH_URL "https://download.pytorch.org/libtorch/cpu/libtorch-shared-with-deps-2.15.0%2Bcpu.zip" CACHE STRING
  "URL of the pinned LibTorch archive"
)

set(VQX_TORCH_SHA256 "f26d7550019005bac238fec4ae316b220b006cfcca29b40d7313c50f26875f60" CACHE STRING
  "SHA256 of the pinned LibTorch archive"
)

if(VQX_DOWNLOAD_TORCH)
  if(VQX_TORCH_URL STREQUAL "" OR VQX_TORCH_SHA256 STREQUAL "")
    message(FATAL_ERROR
      "Set VQX_TORCH_URL"
    )
  endif()

  if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
  endif()

  # Declare where to obtain the prebuilt archive and verify its contents
  FetchContent_Declare(
    vqx_libtorch
    URL "${VQX_TORCH_URL}"
    URL_HASH "SHA256=${VQX_TORCH_SHA256}"
    TLS_VERIFY TRUE
    SOURCE_SUBDIR "_vqx_no_source_build"
  )

  # Download and extract during configuration
  FetchContent_MakeAvailable(vqx_libtorch)

  # Point the package discovery at the extracted distribution
  set(Torch_DIR
    "${vqx_libtorch_SOURCE_DIR}/share/cmake/Torch"
  )

  if(NOT EXISTS "${Torch_DIR}/TorchConfig.cmake")
    message(FATAL_ERROR
      "Expected TorchConfig.cmake in ${Torch_DIR}"
    )
  endif()
endif()

# Populate TORCH_INCLUDE_DIRS, TORCH_LIBRARIES, and TORCH_CXX_FLAGS
find_package(Torch CONFIG REQUIRED)

add_library(vqx_torch INTERFACE)

target_include_directories(vqx_torch INTERFACE
  ${TORCH_INCLUDE_DIRS}
)

target_link_libraries(vqx_torch INTERFACE
  ${TORCH_LIBRARIES}
)

if(TORCH_CXX_FLAGS)
  separate_arguments(
    VQX_TORCH_COMPILE_OPTIONS
    NATIVE_COMMAND
    "${TORCH_CXX_FLAGS}"
  )

  target_compile_options(vqx_torch INTERFACE
    ${VQX_TORCH_COMPILE_OPTIONS}
  )
endif()
