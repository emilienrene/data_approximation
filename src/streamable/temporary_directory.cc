/// @file src/streamable/temporary_directory.cc
/* -------------------------------------------------------------------------- */
#include "streamable/temporary_directory.hh"
#include <random>

namespace scratch_files {

/* -------------------------------------------------------------------------- */

Directory create_directory(const std::filesystem::path& parent) {
    std::random_device random;
    for (;;) {
        auto candidate = std::make_unique<std::filesystem::path>(
            parent / (".approx-" + std::to_string(random()) + "-" + std::to_string(random())));
        std::error_code error;
        if (std::filesystem::create_directory(*candidate, error))
            return Directory(candidate.release(), &remove_directory);
        if (error && error != std::errc::file_exists)
            throw std::filesystem::filesystem_error("Create scratch directory", *candidate, error);
    }
}
}

/* -------------------------------------------------------------------------- */

void scratch_files::remove_directory(const std::filesystem::path* path) noexcept {
    std::error_code ignored;
    std::filesystem::remove_all(*path, ignored);
    delete path;
}

/* -------------------------------------------------------------------------- */
