#include "any360/xex_reader.h"

#include <cstdint>
#include <iomanip>
#include <iostream>

static void print_hex32(const char* label, std::uint32_t value) {
    std::cout << "  " << label << " 0x" << std::hex << std::uppercase
              << std::setw(8) << std::setfill('0') << value << std::dec
              << "\n";
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: any360-cli <file.xex>\n";
        return 2;
    }

    const any360::XexInfo info = any360::XexReader::inspect(argv[1]);
    if (!info.error.empty()) {
        std::cerr << "Error: " << info.error << "\n";
        return 1;
    }

    const char* magic = reinterpret_cast<const char*>(&info.header.magic);
    std::cout << "File: " << argv[1] << "\n";
    std::cout << "XEX container detected\n";
    std::cout << "  Disk size: " << info.encrypted_size << " bytes\n";
    print_hex32("Module flags:", info.header.module_flags);
    print_hex32("Header size:", info.header.file_size);
    print_hex32("Image size:", info.header.image_size);
    print_hex32("Load address:", info.header.load_address);
    print_hex32("File format:", info.header.file_format);

    return 0;
}
