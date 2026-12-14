#pragma once
/// The entire memory map
///
/// ## [Memory Map](https://gbdev.io/pandocs/Memory_Map.html#memory-map)
///
/// Range       | Description                    | Notes
/// ------------|--------------------------------|----------
/// $0000-$3FFF | 16 KiB ROM bank 00             | From cartridge, usually a fixed bank
/// $4000-$7FFF | 16 KiB ROM Bank 01-NN          | From cartridge, switchable bank via mapper (if any)
/// $8000-$9FFF | 8 KiB Video RAM (VRAM)         | In CGB mode, switchable bank 0/1
/// $A000-$BFFF | 8 KiB External RAM             | From cartridge, switchable bank if any
/// $C000-$CFFF | 4 KiB Work RAM (WRAM)          |
/// $D000-$DFFF | 4 KiB Work RAM (WRAM)          | In CGB mode, switchable bank 1-7
/// $E000-$FDFF | Echo RAM (mirror of C000-DDFF) | Nintendo says use of this area is prohibited.
/// $FE00-$FE9F | Object attribute memory (OAM)  |
/// $FEA0-$FEFF | Not Usable                     | Nintendo says use of this area is prohibited.
/// $FF00-$FF7F | I/O Registers                  |
/// $FF80-$FFFE | High RAM (HRAM)                |
/// $FFFF-$FFFF | Interrupt Enable register (IE) |

/// ## External Memory and Hardware
///   Range: $0000-$7FFF, $A000-$BFFF
///
///   external hardware on the cartridge
///   $0000-$7FFF: two mapped ROM banks
///   $A000-$BFFF: one mapped RAM bank
///
///   ## Cartridge Header
///     Range: $0100-$014F
///
///     This area contains information about the program, its entry point,
///     checksums, information about the used MBC chip, the ROM and RAM sizes, etc.
///     Most of the bytes in this area are required to be specified correctly.

/// ## VRAM
///   Range: $8000-$9FFF
///
///   VRAM is, by itself, normal RAM, and may be used as such; however, the PPU interprets it in specific ways.
///   GB: One bank, cannot be changed
///   CGB: Two banks, can be switched to (only in CGB Mode) using the VBK register.

/// ## Echo RAM
///   Range: $E000-$FDFF
///
///   is mapped to WRAM, but only the lower 13 bits of the address lines are connected

/// ## [I/O Ranges](https://gbdev.io/pandocs/Memory_Map.html#io-ranges)
///
/// Range       | First appeared | Purpose
/// ------------|----------------|--------------
/// $FF00       |       DMG      | Joypad input
/// $FF01-$FF02 |       DMG      | Serial transfer
/// $FF04-$FF07 |       DMG      | Timer and divider
/// $FF0F       |       DMG      | Interrupts
/// $FF10-$FF26 |       DMG      | Audio
/// $FF30-$FF3F |       DMG      | Wave pattern
/// $FF40-$FF4B |       DMG      | LCD Control, Status, Position, Scrolling, and Palettes
/// $FF46       |       DMG      | OAM DMA transfer
/// $FF4C-$FF4D |       CGB      | `SYS` and `SPD`
/// $FF4F       |       CGB      | VRAM Bank Select
/// $FF50       |       DMG      | Boot ROM mapping control
/// $FF51-$FF55 |       CGB      | VRAM DMA
/// $FF56       |       CGB      | IR port
/// $FF68-$FF6B |       CGB      | BG / OBJ Palettes
/// $FF6C       |       CGB      | Object priority mode
/// $FF70       |       CGB      | WRAM Bank Select

#include <array>
#include <cstddef>
#include <cstdint>
class Cardridge;

namespace Types
{
    using Byte = std::uint8_t;
    using Address = std::uint16_t;

    template<std::size_t Nm>
    using ByteArray = std::array<Byte, Nm>;

    constexpr std::size_t KIB(std::size_t a)
    {
        return a * 1024;
    }

    constexpr std::size_t VRAM_SIZE = KIB(8);
    constexpr std::size_t WRAM_SIZE = KIB(4);
    constexpr std::size_t OAM_SIZE = 160;
    constexpr std::size_t HRAM_SIZE = 127;
    constexpr std::size_t IO_SIZE = 128;
    constexpr std::size_t IE_SIZE = 1;

    // $8000-$9FFF: Video RAM
    using VRAM = ByteArray<VRAM_SIZE>;
    // $C000-$CFFF and $D000-$DFFF: Work RAM
    using WRAM = ByteArray<WRAM_SIZE>;
    // $FE00-$FE9F: Object Attribute Memory
    using OAM = ByteArray<OAM_SIZE>;
    // $FF00-$FF7F: Input-Output-Register
    using IORegisters = ByteArray<IO_SIZE>;
    // $FF80-$FFFE: High RAM
    using HRAM = ByteArray<HRAM_SIZE>;
    // $FFFF: interupt enabled
    using IE = ByteArray<IE_SIZE>;
}

class MemoryMap
{
  private:
    // Cardridge                      $0000-$3FFF
    // Cardridge                      $4000-$7FFF
    static Types::VRAM _vram;      // $8000-$9FFF
    static Types::WRAM _wram0;     // $C000-$CFFF
    static Types::WRAM _wramX;     // $D000-$DFFF In CGB mode, switchable bank 1-7
    // Echo RAM                       $E000-$FDFF
    static Types::OAM _oam;        // $FE00-$FE9F
    static Types::IORegisters _io; // $FF00-$FF7F
    static Types::HRAM _hram;      // $FF80-$FFFE
    static Types::IE _ie;          // $FFFF-$FFFF interupt enables register

  public:
    MemoryMap() = delete;
    ~MemoryMap() = delete;

    static Types::Byte read(Types::Address address);
    static void write(Types::Address address, Types::Byte value);
};
