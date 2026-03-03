#pragma once

#include <string>
#include <torch/torch.h>
#include <utility>
#include <vector>


/// A lazy-loading image dataset that mirrors PyTorch's ImageFolder.
///
/// Directory layout expected:
///   root_dir/
///     class_a/
///       img1.jpg
///       img2.png
///     class_b/
///       img3.jpg
///       ...
///
/// Images are loaded from disk only when get() is called, keeping
/// memory usage proportional to batch size rather than dataset size.
class ImageFolderDataset
    : public torch::data::datasets::Dataset<ImageFolderDataset> {
public:
  /// Scan `root_dir` for class subdirectories and index all image paths.
  /// @param root_dir  Path to the top-level data folder.
  /// @param img_size  Target square size for resizing (default 64).
  explicit ImageFolderDataset(const std::string &root_dir, int img_size = 64);

  /// Lazily load, preprocess, and return a single example.
  torch::data::Example<> get(size_t index) override;

  /// Total number of images across all classes.
  torch::optional<size_t> size() const override;

  /// Number of distinct class labels discovered.
  int64_t num_classes() const;

  /// Human-readable class name for a given label index.
  const std::string &class_name(int64_t label) const;

private:
  int img_size_;
  std::vector<std::string> classes_;                     // sorted class names
  std::vector<std::pair<std::string, int64_t>> samples_; // (path, label)
};
