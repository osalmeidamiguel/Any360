#include "any360/xex_reader.h"

#include <fstream>
#include <limits>
#include <cstring>

namespace any360 {
namespace {

uint32_t read_be32(const unsigned char* p) {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

} // namespace

XexInfo XexReader::inspect(const std::string& path) {
    XexInfo result{};
    result.header.magic = 0;

    std::ifstream file(path, std::ios::binary);
    if (!file) {
        result.error = "Could not open file: " + path;
        return result;
    }

    file.seekg(0, std::ios::end);
    const std::streamoff size = file.tellg();
    if (size < 0) {
        result.error = "Could not determine file size";
        return result;
    }
    file.seekg(0, std::ios::beg);

    result.encrypted_size = static_cast<std::size_t>(size);
    std::vector<unsigned char> data(static_cast<std::size_t>(size));
    if (!file.read(reinterpret_cast<char*>(data.data()),
                   static_cast<std::streamsize>(data.size()))) {
        result.error = "Could not read file";
        return result;
    }

    if (data.size() < 24) {
        result.error = "File is too small to contain an XEX header";
        return result;
    }

    result.header.magic = read_be32(data.data());

    // XEX magic values are conventionally exposed as "XEX2" or "XEX1".
    if (result.header.magic != 0x58455832 && result.header.magic != 0x58455831) {
        result.error = "Invalid XEX magic (expected XEX2 or XEX1)";
        return result;
    }

    result.header.module_flags = read_be32(data.data() + 4);
    result.header.file_size = read_be32(data.data() + 8);
    result.header.image_size = read_be32(data.data() + 12);
    result.header.load_address = read_be32(data.data() + 16);
    result.header.file_format = read_be32(data.data() + 20);

    if (result.header.file_size > data.size()) {
        result.error = "Header file size exceeds the bytes available on disk";
    }

    return result;
}

} // namespace any360
