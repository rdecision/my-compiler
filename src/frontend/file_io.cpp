#include "frontend/file_io.h"


std::string file_io::readFile(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Could not open file" + path.string());
    }
    return std::string(std::istreambuf_iterator(file),
                    std::istreambuf_iterator<char>());
}

void file_io::runFile(const std::filesystem::path& path) {

}
