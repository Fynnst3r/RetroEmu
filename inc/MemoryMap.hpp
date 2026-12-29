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

#include <cstddef>
#include <cstdint>

namespace MemoryMap
{
    namespace Types
    {
        using Byte = std::uint8_t;
        using Address = std::uint16_t;

        template<std::size_t Nm>
        using ByteArray = Byte[Nm];

        constexpr std::size_t KiB(std::size_t a)
        {
            return a * 1024;
        }

        constexpr std::size_t VRAM_SIZE = KiB(8);
        constexpr std::size_t WRAM_SIZE = KiB(4);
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

    enum Addresses : Types::Address
    {
        // You're sure this belongs here?
        // I mean the rest is just audio, but this single thing is not
        // $FF00    JOYP: Joypad
        JOYP = 0xFF00,
        // $FF10	AUD1SWEEP
        AUD1SWEEP = 0xFF10,
        // $FF11	AUD1LEN
        AUD1LEN = 0xFF11,
        // $FF12	AUD1ENV
        AUD1ENV = 0xFF12,
        // $FF13	AUD1LOW
        AUD1LOW = 0xFF13,
        // $FF14	AUD1HIGH
        AUD1HIGH = 0xFF14,
        // $FF16	AUD2LEN
        AUD2LEN = 0xFF16,
        // $FF17	AUD2ENV
        AUD2ENV = 0xFF17,
        // $FF18	AUD2LOW
        AUD2LOW = 0xFF18,
        // $FF19	AUD2HIGH
        AUD2HIGH = 0xFF19,
        // $FF1A	AUD3ENA
        AUD3ENA = 0xFF1A,
        // $FF1B	AUD3LEN
        AUD3LEN = 0xFF1B,
        // $FF1C	AUD3LEVEL
        AUD3LEVEL = 0xFF1C,
        // $FF1D	AUD3LOW
        AUD3LOW = 0xFF1D,
        // $FF1E	AUD3HIGH
        AUD3HIGH = 0xFF1E,
        // $FF20	AUD4LEN
        AUD4LEN = 0xFF20,
        // $FF21	AUD4ENV
        AUD4ENV = 0xFF21,
        // $FF22	AUD4POLY
        AUD4POLY = 0xFF22,
        // $FF23	AUD4GO
        AUD4GO = 0xFF23,
        // $FF24	AUDVOL
        AUDVOL = 0xFF24,
        // $FF25	AUDTERM
        AUDTERM = 0xFF25,
        // $FF26	AUDENA
        AUDENA = 0xFF26,
        // FF30-FF3F — Wave pattern RAM
        AUDWAVE = 0xFF30,
    };

    void create(const char *romfile);
    void destroy();

    [[nodiscard]] Types::Byte read(Types::Address address);
    void write(Types::Address address, Types::Byte value);
};

using MemAddr = MemoryMap::Types::Address;
