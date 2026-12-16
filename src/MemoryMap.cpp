#include "MemoryMap.hpp"
#include <cassert>
#include <exception>

# ifdef FAIL_ON_TODO
#define todo(msg) assert(false && "Todo:" msg)
#else
    #define todo(msg) (void)msg
#endif

namespace MemoryMap
{
    namespace
    {
        bool g_created = false;

        // Cardridge                $0000-$3FFF
        // Cardridge                $4000-$7FFF
        Types::VRAM g_vram;      // $8000-$9FFF
        Types::WRAM g_wram0;     // $C000-$CFFF
        Types::WRAM g_wramX;     // $D000-$DFFF In CGB mode, switchable bank 1-7
        // Echo RAM                 $E000-$FDFF
        Types::OAM g_oam;        // $FE00-$FE9F
        Types::IORegisters g_io; // $FF00-$FF7F
        Types::HRAM g_hram;      // $FF80-$FFFE
        Types::IE g_ie;          // $FFFF-$FFFF interupt enables register
    }

    class NotCreated : std::exception
    {
        [[nodiscard]] const char *what() const noexcept override
        {
            return "MemoryMap is not created yet, call `MemoryMap::create` first";
        }
    };

    void create()
    {
        if (!g_created)
        {
            g_created = true;
            g_vram = {};
            g_wram0 = {};
            g_wramX = {};
            g_oam = {};
            g_io = {};
            g_hram = {};
            g_ie = {};
            todo("Create the Cartridge based on the game");
        }
    }

    Types::Byte read(Types::Address address)
    {
        if (!g_created) throw NotCreated();
        switch (address >> 12)
        {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3: todo("ROM Bank 00");
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7: todo("ROM Bank 01..");
        case 0x8:
        case 0x9: return MemoryMap::g_vram[address & 0x1FFF];
        case 0xA:
        case 0xB: todo("External RAM");
        case 0xC: return MemoryMap::g_wram0[address & 0x0FFF];
        case 0xD: return MemoryMap::g_wramX[address & 0x0FFF];
        case 0xE: return MemoryMap::g_wram0[address & 0x0FFF];
        case 0xF:
            if (address <= 0xFDFF) return MemoryMap::g_wramX[address & 0x0FFF];
            if (address <= 0xFE9F) return MemoryMap::g_oam[address & 0x00FF];
            if (address <= 0xFEFF) todo("Not usable, revision dependend");
            if (address <= 0xFF7F) return MemoryMap::g_io[address & 0x007F];
            if (address <= 0xFFFE) return MemoryMap::g_hram[address & 0x007F];
            return MemoryMap::g_ie[0];
        default: assert(false && "unreachable");
        }
    }

    void write(Types::Address address, Types::Byte value)
    {
        if (!g_created) throw NotCreated();

        switch (address >> 12)
        {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3: todo("ROM Bank 00"); break;
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7: todo("ROM Bank 01.."); break;
        case 0x8:
        case 0x9: MemoryMap::g_vram[address & 0x1FFF] = value; break;
        case 0xA:
        case 0xB: todo("External RAM"); break;
        case 0xC: MemoryMap::g_wram0[address & 0x0FFF] = value; break;
        case 0xD: MemoryMap::g_wramX[address & 0x0FFF] = value; break;
        case 0xE: MemoryMap::g_wram0[address & 0x0FFF] = value; break;
        case 0xF:
            if (address <= 0xFDFF)
                MemoryMap::g_wramX[address & 0x0FFF] = value;
            else if (address <= 0xFE9F)
                MemoryMap::g_oam[address & 0x00FF] = value;
            else if (address <= 0xFEFF)
                todo("Not usable, revision dependend");
            else if (address <= 0xFF7F)
                MemoryMap::g_io[address & 0x007F] = value;
            else if (address <= 0xFFFE)
                MemoryMap::g_hram[address & 0x007F] = value;
            else
                MemoryMap::g_ie[0] = value;
            break;
        default: assert(false && "unreachable");
        }
    }

}
