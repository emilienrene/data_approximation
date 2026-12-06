/// @file temporary_directory.hh
#ifndef TEMPORARYDIRECTORYHEADERDEF
#define TEMPORARYDIRECTORYHEADERDEF
#include <filesystem>
#include <memory>
#include <system_error>

/// Scoped storage for intermediate files.
namespace scratch_files {
/// Delete the directory tree and release its owned path.
void remove_directory(const std::filesystem::path* path) noexcept;

/// Directory owner whose deleter cleans up intermediate files.
using Directory = std::unique_ptr<const std::filesystem::path, decltype(&remove_directory)>;

/// Create a uniquely named scratch directory under the supplied parent.
Directory create_directory(const std::filesystem::path& parent);
}

#endif // TEMPORARYDIRECTORYHEADERDEF
