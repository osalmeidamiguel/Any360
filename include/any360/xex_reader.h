#pragma once

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>

namespace any360 {

struct XexHeader {
    uint32_t magic;
    uint32_t module_flags;
    uint32_t file_size;
    uint32_t image_size;
    uint32_t load_address;
    uint32_t file_format;
};

struct XexInfo {
    XexHeader header;
    std::size_t encrypted_size;
    std::string error;
};

class XexReader {
public:
    static XexInfo inspect(const std::string& path);
};

} // namespace any360
