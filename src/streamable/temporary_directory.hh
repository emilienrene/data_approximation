/// @file temporary_directory.hh
#ifndef TEMPORARYDIRECTORYHEADERDEF
#define TEMPORARYDIRECTORYHEADERDEF
#include <filesystem>
#include <memory>
#include <random>
#include <system_error>

/// Scoped storage for intermediate files.
namespace scratch_files {
/// Delete the directory tree and release its owned path.
inline void remove_directory(const std::filesystem::path* path) noexcept {
    std::error_code ignored;
    std::filesystem::remove_all(*path, ignored);
    delete path;
}

/// Directory owner whose deleter cleans up intermediate files.
using Directory = std::unique_ptr<const std::filesystem::path, decltype(&remove_directory)>;

/// Create a uniquely named scratch directory under the supplied parent.
inline Directory create_directory(const std::filesystem::path& parent) {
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

#endif // TEMPORARYDIRECTORYHEADERDEF
