cmake_minimum_required(VERSION 3.18)
project(ImageClassification LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Find packages installed by vcpkg ──────────────────────────────
find_package(Torch REQUIRED)
find_package(OpenCV REQUIRED)

# ── Print discovered paths (useful for debugging) ────────────────
message(STATUS "Torch libraries : ${TORCH_LIBRARIES}")
message(STATUS "Torch include   : ${TORCH_INCLUDE_DIRS}")
message(STATUS "OpenCV libraries: ${OpenCV_LIBS}")
message(STATUS "OpenCV include  : ${OpenCV_INCLUDE_DIRS}")

# ── Main executable ──────────────────────────────────────────────
add_executable(main src/main.cpp src/ImageFolderDataset.cpp)

target_include_directories(main PRIVATE
    ${TORCH_INCLUDE_DIRS}
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(main PRIVATE
    ${TORCH_LIBRARIES}
    ${OpenCV_LIBS}
)

# ── Ensure correct runtime DLLs are copied on Windows ───────────
if(MSVC)
    file(GLOB TORCH_DLLS "${TORCH_INSTALL_PREFIX}/lib/*.dll")
    add_custom_command(TARGET main POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${TORCH_DLLS}
        $<TARGET_FILE_DIR:main>
    )
endif()
