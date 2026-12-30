#include "MBC.hpp"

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
