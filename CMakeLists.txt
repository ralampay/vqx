cmake_minimum_required(VERSION 3.20)

project(vqx LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

option(VQX_WITH_TORCH "Link LibTorch for model inference" OFF)

add_library(vqx_core
  src/vqx/args.cpp
  src/vqx/model/validator.cpp
  src/vqx/commands/evaluate.cpp
)

target_compile_features(vqx_core PUBLIC cxx_std_23)

target_include_directories(vqx_core PUBLIC
  "${PROJECT_SOURCE_DIR}/include"
)

if(VQX_WITH_TORCH)
  include(cmake/dependencies/Torch.cmake)

  target_sources(vqx_core PRIVATE
    src/vqx/model/checkpoint.cpp
  )

  target_link_libraries(vqx_core PUBLIC vqx_torch)
endif()

add_executable(vqx
  src/main.cpp
)

target_link_libraries(vqx PRIVATE vqx_core)

if(BUILD_TESTING)
  include(cmake/dependencies/GoogleTest.cmake)
  add_subdirectory(tests)
endif()
