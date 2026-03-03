#include "ImageFolderDataset.h"

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

// ── Supported image extensions ──────────────────────────────────────
static bool is_image_file(const fs::path &p) {
  static const std::vector<std::string> exts = {
      ".jpg", ".jpeg", ".png", ".bmp", ".tiff", ".tif", ".webp"};
  auto ext = p.extension().string();
  std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
  return std::find(exts.begin(), exts.end(), ext) != exts.end();
}

// ── Constructor: scan directories, build index ──────────────────────
ImageFolderDataset::ImageFolderDataset(const std::string &root_dir,
                                       int img_size)
    : img_size_(img_size) {

  if (!fs::exists(root_dir) || !fs::is_directory(root_dir)) {
    throw std::runtime_error(
        "ImageFolderDataset: root directory does not exist: " + root_dir);
  }

  // Collect class subdirectories (sorted alphabetically for
  // deterministic label assignment).
  for (auto &entry : fs::directory_iterator(root_dir)) {
    if (entry.is_directory()) {
      classes_.push_back(entry.path().filename().string());
    }
  }
  std::sort(classes_.begin(), classes_.end());

  if (classes_.empty()) {
    throw std::runtime_error(
        "ImageFolderDataset: no class subdirectories found in " + root_dir);
  }

  // Index every image file with its label.
  for (int64_t label = 0; label < static_cast<int64_t>(classes_.size());
       ++label) {
    fs::path class_dir = fs::path(root_dir) / classes_[label];
    for (auto &img_entry : fs::directory_iterator(class_dir)) {
      if (img_entry.is_regular_file() && is_image_file(img_entry.path())) {
        samples_.emplace_back(img_entry.path().string(), label);
      }
    }
  }

  if (samples_.empty()) {
    throw std::runtime_error("ImageFolderDataset: no image files found in " +
                             root_dir);
  }

  std::cout << "[ImageFolderDataset] Indexed " << samples_.size()
            << " images across " << classes_.size() << " classes";
  for (size_t i = 0; i < classes_.size(); ++i) {
    std::cout << (i == 0 ? ": " : ", ") << classes_[i];
  }
  std::cout << std::endl;
}

// ── Lazy get(): load image from disk → preprocess → tensor ──────────
torch::data::Example<> ImageFolderDataset::get(size_t index) {
  const auto &[path, label] = samples_.at(index);

  // 1. Load image as BGR (OpenCV default)
  cv::Mat img = cv::imread(path, cv::IMREAD_COLOR);
  if (img.empty()) {
    throw std::runtime_error("ImageFolderDataset: failed to load image: " +
                             path);
  }

  // 2. Resize to target dimensions
  cv::resize(img, img, cv::Size(img_size_, img_size_));

  // 3. Convert BGR → RGB
  cv::cvtColor(img, img, cv::COLOR_BGR2RGB);

  // 4. Convert cv::Mat → torch::Tensor
  //    cv::Mat is HWC with uint8 values [0, 255].
  //    We need a float32 CHW tensor with values [0, 1].
  torch::Tensor tensor = torch::from_blob(img.data, {img.rows, img.cols, 3},
                                          torch::kByte)
                             .clone(); // clone so the tensor owns its memory

  tensor = tensor.to(torch::kFloat32).div(255.0); // normalize
  tensor = tensor.permute({2, 0, 1});             // HWC → CHW

  // 5. Label as a scalar int64 tensor
  torch::Tensor label_tensor = torch::tensor(label, torch::kInt64);

  return {tensor, label_tensor};
}

// ── size() ──────────────────────────────────────────────────────────
torch::optional<size_t> ImageFolderDataset::size() const {
  return samples_.size();
}

// ── Helpers ─────────────────────────────────────────────────────────
int64_t ImageFolderDataset::num_classes() const {
  return static_cast<int64_t>(classes_.size());
}

const std::string &ImageFolderDataset::class_name(int64_t label) const {
  return classes_.at(static_cast<size_t>(label));
}
