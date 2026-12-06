#include <filesystem>
#include <iostream>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

const fs::path root = fs::path(__FILE__).parent_path();

int main() {
    fs::path input = root / ".." / "data" / "input.txt";
    fs::path output = root / ".." / "data" / "output.txt";

    // Copy original file
    fs::copy_file(input, output, fs::copy_options::overwrite_existing);

    // Write new content
    std::ofstream file(output);

    for (int i = 1; i <= 10; i++) {
        file << "Hello " << i << '\n';
    }
}