#include <gtest/gtest.h>

#include "vqx/model/metadata.hpp"
#include "vqx/model/validator.hpp"

class ModelMetadataTest : public ::testing::Test {
  protected:
  vqx::model::Metadata metadata{
    .schema_version = "1.0",
    .libreyolo_version = "1.8.0",
    .model_family = "yolox",
    .size = "m",
    .task = "detect",
    .nc = 6,
    .names = {
      {0, "person"},
      {1, "bicycle"},
      {2, "motorcycle"},
      {3, "car"},
      {4, "bus"},
      {5, "truck"}
    },
    .imgsz = 640
  };
};

TEST_F(ModelMetadataTest, AcceptsValidMetadata) {
  EXPECT_TRUE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsClassCountMismatch) {
  metadata.nc = 7;

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsUnsupportedSchemaVersion) {
  metadata.schema_version = "2.0";

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsUnsupportedModelFamily) {
  metadata.model_family = "yolo26";

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsUnsupportedTask) {
  metadata.task = "invalid_task";

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsEmptyModelSize) {
  metadata.size.clear();

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsZeroImageSize) {
  metadata.imgsz = 0;

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsNegativeImageSize) {
  metadata.imgsz = -1;

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsZeroClasses) {
  metadata.nc = 0;

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsNegativeClassCounts) {
  metadata.nc = -1;

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsNonContiguousLabels) {
  metadata.nc = 2;
  metadata.names = {
    {0, "person"},
    {2, "vehicle"}
  };

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}

TEST_F(ModelMetadataTest, RejectsEmptyClassName) {
  metadata.names.at(3).clear();

  EXPECT_FALSE(vqx::model::is_valid(metadata));
}
