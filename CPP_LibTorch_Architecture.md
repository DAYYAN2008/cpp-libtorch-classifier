# Image Classification System in C++ using LibTorch

## Option 2 — Complete C++ Training + Inference Pipeline (Agent-Optimized)

---
# 1. Executive Summary
This project implements an end-to-end Convolutional Neural Network (CNN) for image classification entirely in C++ using LibTorch (PyTorch C++ API). 

Training, validation, and inference all occur natively in C++. This approach maximizes system-level understanding, performance control, and memory management awareness. 

---
# 2. Technology Stack
**Core Technologies:**
- C++17 / C++20
- LibTorch (PyTorch C++ API)
- OpenCV (Image loading & preprocessing)
- CMake & **Vcpkg** (Crucial: Vcpkg will automate the fetching and linking of OpenCV and LibTorch binaries)

**Development Environment:**
- Google Antigravity (Agentic IDE)
- Claude Opus 4.6 (Primary reasoning agent for C++ syntax and CMake configurations)

---
# 3. System Architecture & Memory Management
*Critical Constraint:* To prevent out-of-memory crashes on systems with limited memory (e.g., 8GB RAM), the architecture strictly avoids pre-loading datasets. 

**High-Level Flow:**
`Disk Storage` -> `Streaming Dataset Loader (Batched)` -> `Preprocessing Module (OpenCV)` -> `Tensor Conversion` -> `CNN Model` -> `Training/Eval Engine` -> `Checkpointing (.pt)`

---
# 4. Agent Delegation & Component Breakdown
*Structure designed for Google Antigravity's Manager View. Assign these modules to parallel agents.*

## Agent Task 1: Environment & Build System (CMake)
- **Objective:** Create a `CMakeLists.txt` that correctly links `torch` and `opencv_core`.
- **Artifact Expected:** A compiled `Hello World` executable that successfully prints a LibTorch tensor and an OpenCV Mat version.

## Agent Task 2: Streaming Dataset Module
- **Objective:** Subclass `torch::data::datasets::Dataset`.
- **Implementation:** - Must use `torch::data::make_data_loader` to stream images directly from the directory into memory in small batches (e.g., 16 or 32).
  - Implement label encoding and directory traversal.

## Agent Task 3: Preprocessing Module
- **Objective:** Convert OpenCV `cv::Mat` to `torch::Tensor`.
- **Implementation:** Resize to fixed dimensions, normalize pixel values to [0, 1], and permute channels from HWC (OpenCV default) to CHW (LibTorch requirement).

## Agent Task 4: Model Architecture (The CNN)
- **Structure:**
  - `Conv2d` -> `BatchNorm2d` -> `ReLU` -> `MaxPool2d` (Adding BatchNorm prevents vanishing gradients in C++ where debugging is harder).
  - `Conv2d` -> `BatchNorm2d` -> `ReLU` -> `MaxPool2d`
  - `Flatten`
  - `Linear` (Fully Connected) -> `Dropout` -> `Softmax`

## Agent Task 5: Training & Evaluation Engines
- **Training Loop:** CrossEntropyLoss, Adam Optimizer. Must explicitly zero gradients using `optimizer.zero_grad()`.
- **Evaluation Loop:** Must wrap the evaluation pass in `torch::NoGradGuard` to disable gradient tracking and drastically reduce memory consumption during validation.
- **Checkpointing:** Serialize and save model weights (`model.pt`) and optimizer state every 5 epochs using `torch::save`.

---
# 5. Workflow Execution in Antigravity
1. **Initialize Workspace:** Set Opus 4.6 effort to `max` for the initial CMake architecture generation.
2. **Parallel Subtasks:** Spin up sub-agents to draft the Dataset Loader and Model Class simultaneously.
3. **Artifact Verification:** Have the agent compile and run the Evaluation Engine on a dummy tensor before attaching the real dataset.