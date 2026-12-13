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
