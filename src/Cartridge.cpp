// #include <filesystem>
#include <fstream>
#include <iostream>

#include "Cartridge.hpp"
#include "Error.hpp"
#include "Utils.hpp"

// static unsigned pow2ceil(unsigned n)
// {
//     --n;
//     n |= n >> 1;
//     n |= n >> 2;
//     n |= n >> 4;
//     n |= n >> 8;
//     ++n;

//     return n;
// }

Cartridge::Cartridge(const char *romfile)
{
    std::ifstream file(romfile, std::ios_base::binary | std::ios_base::in);

    if (!file.is_open()) throw FailedToOpen();

    char buffer[0x0150] = {};
    file.read(buffer, 0x0150);

    const CartridgeHeader header = *reinterpret_cast<const CartridgeHeader *>(buffer + 0x0100);

    std::cout << header << std::endl;

    unsigned short rambanks = 0;
    switch (header.ram_size)
    {
    case 0x0:
        rambanks = header.cartridge_type == CartridgeType::MBC2
                || header.cartridge_type == CartridgeType::MBC2_BATTERY
            ? 1
            : 0;
        break;
    case 0x2: rambanks = 1; break;
    case 0x3: rambanks = 4; break;
    case 0x4: rambanks = 16; break;
    case 0x5: rambanks = 8; break;
    default: throw UnknownRamSize();
    }

    unsigned short rombanks = 2;
    switch (header.rom_size)
    {
    case 0x00: rombanks = 2; break;
    case 0x01: rombanks = 4; break;
    case 0x02: rombanks = 8; break;
    case 0x03: rombanks = 16; break;
    case 0x04: rombanks = 32; break;
    case 0x05: rombanks = 64; break;
    case 0x06: rombanks = 128; break;
    case 0x07: rombanks = 256; break;
    case 0x08: rombanks = 512; break;

    // Only listed in unofficial docs. No cartridges or ROM files using these sizes are known.
    // As the other ROM sizes are all powers of 2,
    // these are likely inaccurate. The source of these values is unknown
    case 0x52: rombanks = 72; break;
    case 0x53: rombanks = 80; break;
    case 0x54: rombanks = 96; break;
    default: throw UnknownRomSize();
    }

    // const auto file_size = std::filesystem::file_size(romfile);
    // const auto rombanks = std::max<Address>(pow2ceil(file_size / Mem::RomBankSize), {2});

    // depends only on if gbc or not (I dont want to support gbc for the moment)
    const unsigned short wrambanks = 2;

    switch (header.cartridge_type)
    {
    case CartridgeType::ROM:
    case CartridgeType::ROM_RAM:
    case CartridgeType::ROM_RAM_BATTERY: _mbc = new NoMBC(rambanks, rombanks, wrambanks); break;
    default: todo("The other MBCS");
    }
}
