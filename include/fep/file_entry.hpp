#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace fep {

struct FileEntry {
    std::filesystem::path path;
    bool is_directory = false;
    std::uintmax_t size = 0;  // 0 for directories
};

// Lists the immediate children of `dir`, directories first, then by name.
// On failure returns an empty vector and sets `ec`.
std::vector<FileEntry> list_directory(const std::filesystem::path& dir, std::error_code& ec);

// Formats a byte count as a short human-readable string, e.g. "1.5 KB".
std::string format_size(std::uintmax_t bytes);

}  // namespace fep
