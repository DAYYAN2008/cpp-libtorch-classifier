#include "ImageFolderDataset.h"
#include <iostream>
#include <torch/torch.h>


int main() {
  std::cout << "========================================" << std::endl;
  std::cout << "  Image Classification — Dataset Loader" << std::endl;
  std::cout << "========================================\n" << std::endl;

  // ── Configuration ────────────────────────────────────────────────
  const std::string data_dir =
      "data"; // expects data/class_a/, data/class_b/, ...
  const int img_size = 64;
  const int batch_size = 16;

  // ── Create dataset (indexes paths only — no images in memory) ───
  auto dataset = ImageFolderDataset(data_dir, img_size)
                     .map(torch::data::transforms::Stack<>());

  // ── Wrap in a DataLoader (lazy batched loading) ─────────────────
  auto data_loader = torch::data::make_data_loader(
      std::move(dataset),
      torch::data::DataLoaderOptions().batch_size(batch_size).workers(0));

  // ── Iterate one batch to verify everything works ────────────────
  std::cout << "\n--- Iterating first batch (batch_size=" << batch_size
            << ") ---" << std::endl;

  for (auto &batch : *data_loader) {
    auto images = batch.data;   // [B, C, H, W]
    auto labels = batch.target; // [B]

    std::cout << "  Images tensor shape : " << images.sizes() << std::endl;
    std::cout << "  Labels tensor shape : " << labels.sizes() << std::endl;
    std::cout << "  Pixel value range   : [" << images.min().item<float>()
              << ", " << images.max().item<float>() << "]" << std::endl;
    std::cout << "  Labels              : " << labels << std::endl;
    break; // one batch is enough to prove it works
  }

  std::cout << "\n========================================" << std::endl;
  std::cout << "  Dataset loader verified successfully!" << std::endl;
  std::cout << "========================================" << std::endl;

  return 0;
}
