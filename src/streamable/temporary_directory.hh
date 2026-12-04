#pragma once

#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>

// Owns scratch files throughout preprocessing or a disk-backed spline's lifetime.
class TemporaryDirectory {
public:
    explicit TemporaryDirectory(const std::filesystem::path& parent) {
        std::random_device random;
        for (;;) {
            path = parent / (".approx-" + std::to_string(random()) + "-" + std::to_string(random()));
            std::error_code error;
            if (std::filesystem::create_directory(path, error)) break;
            if (error && error != std::errc::file_exists)
                throw std::filesystem::filesystem_error("Create scratch directory", path, error);
        }
    }
    ~TemporaryDirectory() {
        std::error_code ignored;
        std::filesystem::remove_all(path, ignored);
    }
    TemporaryDirectory(const TemporaryDirectory&) = delete;
    TemporaryDirectory& operator=(const TemporaryDirectory&) = delete;
    std::filesystem::path path;
};
