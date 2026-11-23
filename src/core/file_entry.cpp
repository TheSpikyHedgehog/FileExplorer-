#include "fep/file_entry.hpp"

#include <algorithm>
#include <array>
#include <cstdio>

namespace fs = std::filesystem;

namespace fep {

std::vector<FileEntry> list_directory(const fs::path& dir, std::error_code& ec) {
    std::vector<FileEntry> entries;

    fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied, ec);
    if (ec) {
        return entries;
    }

    for (const fs::directory_iterator end; it != end; it.increment(ec)) {
        if (ec) {
            return {};
        }
        std::error_code entry_ec;
        FileEntry entry;
        entry.path = it->path();
        entry.is_directory = it->is_directory(entry_ec);
        if (!entry.is_directory) {
            const auto size = it->file_size(entry_ec);
            entry.size = entry_ec ? 0 : size;
        }
        entries.push_back(std::move(entry));
    }

    std::sort(entries.begin(), entries.end(), [](const FileEntry& a, const FileEntry& b) {
        if (a.is_directory != b.is_directory) {
            return a.is_directory;
        }
        return a.path.filename() < b.path.filename();
    });

    return entries;
}

std::string format_size(std::uintmax_t bytes) {
    constexpr std::array<const char*, 5> units{"B", "KB", "MB", "GB", "TB"};

    if (bytes < 1024) {
        return std::to_string(bytes) + " B";
    }

    auto value = static_cast<double>(bytes);
    std::size_t unit = 0;
    while (value >= 1024.0 && unit + 1 < units.size()) {
        value /= 1024.0;
        ++unit;
    }

    std::array<char, 32> buffer{};
    std::snprintf(buffer.data(), buffer.size(), "%.1f %s", value, units[unit]);
    return buffer.data();
}

}  // namespace fep
