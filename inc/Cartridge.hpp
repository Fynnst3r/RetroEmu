#include <cstring>
#include <ios>
#include <ostream>
#include "MBC.hpp"
#include "MemoryMap.hpp"

using MemoryMap::Types::Address;
using MemoryMap::Types::Byte;
using MemoryMap::Types::ByteArray;
using MemoryMap::Types::KiB;

// https://gbdev.io/pandocs/The_Cartridge_Header.html#0147--cartridge-type
// https://gbdev.io/pandocs/MBCs.html
enum class CartridgeType : std::uint8_t
{
    ROM = 0x00,
    MBC1 = 0x01,
    MBC1_RAM = 0x02,
    MBC1_RAM_BATTERY = 0x03,
    MBC2 = 0x05,
    MBC2_BATTERY = 0x06,
    // No licensed cartridge makes use of this option. The exact behavior is unknown
    ROM_RAM = 0x08,
    // No licensed cartridge makes use of this option. The exact behavior is unknown
    ROM_RAM_BATTERY = 0x09,
    MMM01 = 0x0B,
    MMM01_RAM = 0x0C,
    MMM01_RAM_BATTERY = 0x0D,
    MBC3_TIMER_BATTERY = 0x0F,
    // MBC3 with 64 KiB of SRAM refers to MBC30, used only in Pocket Monsters: Crystal Version (the Japanese version of Pokémon Crystal Version).
    MBC3_TIMER_RAM_BATTERY = 0x10,
    MBC3 = 0x11,
    // MBC3 with 64 KiB of SRAM refers to MBC30, used only in Pocket Monsters: Crystal Version (the Japanese version of Pokémon Crystal Version).
    MBC3_RAM = 0x12,
    // MBC3 with 64 KiB of SRAM refers to MBC30, used only in Pocket Monsters: Crystal Version (the Japanese version of Pokémon Crystal Version).
    MBC3_RAM_BATTERY = 0x13,
    MBC5 = 0x19,
    MBC5_RAM = 0x1A,
    MBC5_RAM_BATTERY = 0x1B,
    MBC5_RUMBLE = 0x1C,
    MBC5_RUMBLE_RAM = 0x1D,
    MBC5_RUMBLE_RAM_BATTERY = 0x1E,
    MBC6 = 0x20,
    MBC7_SENSOR_RUMBLE_RAM_BATTERY = 0x22,
    POCKET_CAMERA = 0xFC,
    BANDAI_TAMA5 = 0xFD,
    HuC3 = 0xFE,
    HuC1_RAM_BATTERY = 0xFF,
};

static inline std::ostream &operator<<(std::ostream &os, CartridgeType type)
{
    switch (type)
    {
    case CartridgeType::ROM: return os << "ROM";
    case CartridgeType::MBC1: return os << "MBC1";
    case CartridgeType::MBC1_RAM: return os << "MBC1_RAM";
    case CartridgeType::MBC1_RAM_BATTERY: return os << "MBC1_RAM_BATTERY";
    case CartridgeType::MBC2: return os << "MBC2";
    case CartridgeType::MBC2_BATTERY: return os << "MBC2_BATTERY";
    case CartridgeType::ROM_RAM: return os << "ROM_RAM";
    case CartridgeType::ROM_RAM_BATTERY: return os << "ROM_RAM_BATTERY";
    case CartridgeType::MMM01: return os << "MMM01";
    case CartridgeType::MMM01_RAM: return os << "MMM01_RAM";
    case CartridgeType::MMM01_RAM_BATTERY: return os << "MMM01_RAM_BATTERY";
    case CartridgeType::MBC3_TIMER_BATTERY: return os << "MBC3_TIMER_BATTERY";
    case CartridgeType::MBC3_TIMER_RAM_BATTERY: return os << "MBC3_TIMER_RAM_BATTERY";
    case CartridgeType::MBC3: return os << "MBC3";
    case CartridgeType::MBC3_RAM: return os << "MBC3_RAM";
    case CartridgeType::MBC3_RAM_BATTERY: return os << "MBC3_RAM_BATTERY";
    case CartridgeType::MBC5: return os << "MBC5";
    case CartridgeType::MBC5_RAM: return os << "MBC5_RAM";
    case CartridgeType::MBC5_RAM_BATTERY: return os << "MBC5_RAM_BATTERY";
    case CartridgeType::MBC5_RUMBLE: return os << "MBC5_RUMBLE";
    case CartridgeType::MBC5_RUMBLE_RAM: return os << "MBC5_RUMBLE_RAM";
    case CartridgeType::MBC5_RUMBLE_RAM_BATTERY: return os << "MBC5_RUMBLE_RAM_BATTERY";
    case CartridgeType::MBC6: return os << "MBC6";
    case CartridgeType::MBC7_SENSOR_RUMBLE_RAM_BATTERY:
        return os << "MBC7_SENSOR_RUMBLE_RAM_BATTERY";
    case CartridgeType::POCKET_CAMERA: return os << "POCKET_CAMERA";
    case CartridgeType::BANDAI_TAMA5: return os << "BANDAI_TAMA5";
    case CartridgeType::HuC3: return os << "HuC3";
    case CartridgeType::HuC1_RAM_BATTERY: return os << "HuC1_RAM_BATTERY";
    }
    unreachable();
}

enum class MapperType
{
    NoMBC,
    MBC1,
    MBC2,
    MBC3,
    MMM01,
    MBC5,
    MBC6,
    MBC7,
    POCKET_CAMERA,
    BANDAI_TAMA5,
    Huc3,
    HuC1,
};

// https://gbdev.io/pandocs/The_Cartridge_Header.html
struct CartridgeHeader
{
    std::uint32_t entry_point;
    std::uint8_t nintendo_header[48];
    std::uint8_t title[11];
    std::uint8_t manufacturer_code[4];
    std::uint8_t cgb_flag;
    std::uint16_t new_licensee_code;
    std::uint8_t sgb_flag;
    CartridgeType cartridge_type;

    // actual ROM size is given by 32 KiB * (1 << <value>):
    std::uint8_t rom_size;

    // If the cartridge type does not include RAM, should be set to 0
    // | Code| SRAM size   | Comment                        |
    // |:----|:------------|:-------------------------------|
    // | $00 | 0           | No RAM                         |
    // | $01 | -           | Unused (and therefore unknown) |
    // | $02 | 8 KiB       | 1 bank                         |
    // | $03 | 32 KiB      | 4 banks of 8 KiB each          |
    // | $04 | 128 KiB     | 16 banks of 8 KiB each         |
    // | $05 | 64 KiB      | 8 banks of 8 KiB each          |
    std::uint8_t ram_size;
    std::uint8_t destination_code;
    std::uint8_t old_licensee_code;
    std::uint8_t ROM_version;

    // The boot ROM verifies this checksum.
    // If the `header_checksum` does not match the lower 8 bits of checksum,
    // the boot ROM will lock up and the program in the cartridge won't run.
    // 
    // The checksum gets calculated like this:
    // ```C
    // uint8_t checksum = 0;
    // for (uint16_t address = 0x0134; address <= 0x014C; address++) {
    //     checksum = checksum - rom[address] - 1;
    // }
    // ```
    // that's the header from the `title` till the `ROM_version`
    std::uint8_t header_checksum;

    // These bytes contain a 16-bit (big-endian) checksum simply computed as the sum
    // of all the bytes of the cartridge ROM (except these two checksum bytes).
    // This checksum is not verified.
    std::uint16_t global_checksum;

    friend std::ostream &operator<<(std::ostream &os, CartridgeHeader header)
    {
        (os << "Title: ").write(reinterpret_cast<const char *>(header.title), 11) << '\n';
        os << "Version: " << static_cast<unsigned int>(header.ROM_version) << '\n';

        os << std::hex << std::uppercase;
        os << "Entry point: 0x" << header.entry_point << '\n';
        os << "CGB Flag: 0x" << static_cast<unsigned int>(header.cgb_flag) << '\n';
        os << "SGB Flag: 0x" << static_cast<unsigned int>(header.sgb_flag) << '\n';
        os << '\n';

        os << "Old Licensee Code: 0x" << static_cast<unsigned int>(header.old_licensee_code)
           << '\n';
        os << "New Licensee Code: 0x" << header.new_licensee_code << '\n';
        os << "Destination Code: ";
        switch (header.destination_code)
        {
        case 0x0: os << "Japan (and possibly overseas)\n"; break;
        case 0x1: os << "Overseas only\n"; break;
        default:
            os << "Unknown Destination Code: `" << std::dec
               << static_cast<unsigned int>(header.rom_size) << std::hex << "`\n";
        }

        os << "Cartridge Type: " << header.cartridge_type << '\n';

        os << "ROM Size: ";
        switch (header.rom_size)
        {
        case 0x00: os << "0x" << 2 * KiB(8) << " KiB\n"; break;
        case 0x01: os << "0x" << 4 * KiB(8) << " KiB\n"; break;
        case 0x02: os << "0x" << 8 * KiB(8) << " KiB\n"; break;
        case 0x03: os << "0x" << 16 * KiB(8) << " KiB\n"; break;
        case 0x04: os << "0x" << 32 * KiB(8) << " KiB\n"; break;
        case 0x05: os << "0x" << 64 * KiB(8) << " KiB\n"; break;
        case 0x06: os << "0x" << 128 * KiB(8) << " KiB\n"; break;
        case 0x07: os << "0x" << 256 * KiB(8) << " KiB\n"; break;
        case 0x08: os << "0x" << 512 * KiB(8) << " KiB\n"; break;

        // Only listed in unofficial docs. No cartridges or ROM files using these sizes are known.
        // As the other ROM sizes are all powers of 2,
        // these are likely inaccurate. The source of these values is unknown
        case 0x52: os << "0x" << 72 * KiB(8) << " KiB (Unofficial)\n"; break;
        case 0x53: os << "0x" << 80 * KiB(8) << " KiB (Unofficial)\n"; break;
        case 0x54: os << "0x" << 96 * KiB(8) << " KiB (Unofficial)\n"; break;
        default:
            os << "Unknown ROM value: `" << std::dec << static_cast<unsigned int>(header.rom_size)
               << std::hex << "`\n";
        }

        os << "RAM Size: ";
        switch (header.ram_size)
        {
        case 0x0:
            if (header.cartridge_type == CartridgeType::MBC2
                || header.cartridge_type == CartridgeType::MBC2_BATTERY)
                os << "0x" << KiB(16) << " KiB (technically only 512 half-bytes but they loop)\n";
            else
                os << "0x" << 0 << " KiB\n";

            break;
        case 0x2: os << "0x" << 1 * KiB(16) << " KiB\n"; break;
        case 0x3: os << "0x" << 4 * KiB(16) << " KiB\n"; break;
        case 0x4: os << "0x" << 16 * KiB(16) << " KiB\n"; break;
        case 0x5: os << "0x" << 8 * KiB(16) << " KiB\n"; break;
        default:
            os << "Unknown RAM value: `" << std::dec << static_cast<unsigned int>(header.ram_size)
               << std::hex << "`\n";
        }

        os << std::dec;
        os << "Header Checksum: " << static_cast<unsigned int>(header.header_checksum) << '\n';
        os << "Global Checksum: " << static_cast<unsigned int>(header.global_checksum) << "\n";

        os << "Nintendo header: ";
        const std::uint8_t correct_header[] = {
            0xCE, 0xED, 0x66, 0x66, 0xCC, 0x0D, 0x00, 0x0B, 0x03, 0x73, 0x00, 0x83,
            0x00, 0x0C, 0x00, 0x0D, 0x00, 0x08, 0x11, 0x1F, 0x88, 0x89, 0x00, 0x0E,
            0xDC, 0xCC, 0x6E, 0xE6, 0xDD, 0xDD, 0xD9, 0x99, 0xBB, 0xBB, 0x67, 0x63,
            0x6E, 0x0E, 0xEC, 0xCC, 0xDD, 0xDC, 0x99, 0x9F, 0xBB, 0xB9, 0x33, 0x3E,
        };

        if (memcmp(header.nintendo_header, correct_header, sizeof(correct_header)) == 0)
            os << "Valid\n";
        else
            os << "Invalid\n";
        return os;
    }
};

static_assert(sizeof(CartridgeHeader) == 80, "The cartridge header must be exactly 80 bytes");

class Cartridge
{
  public:
    Cartridge(const char *romfile);
    ~Cartridge() = default;

    void write(Address address, Byte value) { this->_mbc->write(address, value); }

    [[nodiscard]] Byte read(Address address) { return this->_mbc->read(address); }

  private:
    MBC *_mbc;
};
