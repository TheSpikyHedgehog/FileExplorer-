#include <filesystem>
#include <iostream>
#include <system_error>

#include "fep/file_entry.hpp"
#include "fep/version.hpp"

int main(int argc, char* argv[]) {
    const std::filesystem::path dir = argc > 1 ? std::filesystem::path(argv[1])
                                               : std::filesystem::current_path();

    std::cout << fep::kProjectName << " v" << fep::kVersion << '\n';
    std::cout << "Listing: " << dir.string() << "\n\n";

    std::error_code ec;
    const auto entries = fep::list_directory(dir, ec);
    if (ec) {
        std::cerr << "Error: " << ec.message() << '\n';
        return 1;
    }   

    for (const auto& entry : entries) {
        if (entry.is_directory) {
            std::cout << "  [DIR]       " << entry.path.filename().string() << '\n';
        } else {
            std::cout << "  " << fep::format_size(entry.size) << "\t" << entry.path.filename().string()
                      << '\n';
        }
    }
    std::cout << "hello world" << "\n";

    return 0;
}
