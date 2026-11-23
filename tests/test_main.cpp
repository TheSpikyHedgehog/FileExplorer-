#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "fep/file_entry.hpp"

namespace {

int g_failures = 0;

void check(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++g_failures;
    }
}

void test_format_size() {
    check(fep::format_size(0) == "0 B", "format_size(0)");
    check(fep::format_size(1023) == "1023 B", "format_size(1023)");
    check(fep::format_size(1024) == "1.0 KB", "format_size(1024)");
    check(fep::format_size(1536) == "1.5 KB", "format_size(1536)");
    check(fep::format_size(1024ULL * 1024 * 1024) == "1.0 GB", "format_size(1 GiB)");
}

void test_list_directory() {
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / "fep_tests_list_directory";
    fs::remove_all(root);
    fs::create_directories(root / "b_dir");
    std::ofstream(root / "a_file.txt") << "hello";

    std::error_code ec;
    const auto entries = fep::list_directory(root, ec);
    check(!ec, "list_directory succeeds");
    check(entries.size() == 2, "list_directory returns 2 entries");
    if (entries.size() == 2) {
        check(entries[0].is_directory, "directories are listed first");
        check(entries[1].path.filename() == "a_file.txt", "file listed second");
        check(entries[1].size == 5, "file size is 5 bytes");
    }

    fep::list_directory(root / "does_not_exist", ec);
    check(static_cast<bool>(ec), "missing directory sets error_code");

    fs::remove_all(root);
}

}  // namespace

int main() {
    test_format_size();
    test_list_directory();

    if (g_failures == 0) {
        std::cout << "All tests passed\n";
        return 0;
    }
    std::cerr << g_failures << " test(s) failed\n";
    return 1;
}
