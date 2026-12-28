#include "MemoryMap.hpp"
#include "Cartridge.hpp"
#include "Error.hpp"
#include "Utils.hpp"

namespace MemoryMap
{
    namespace
    {
        Cartridge *g_cartridge = nullptr;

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

    void create(const char *romfile)
    {
        if (g_cartridge == nullptr)
        {
            g_cartridge = new Cartridge(romfile);
        }
    }

    void destroy()
    {
        delete g_cartridge;
        g_cartridge = nullptr;
    }

    [[nodiscard]] Types::Byte read(Types::Address address)
    {
        if (g_cartridge == nullptr) throw NotCreated();
        switch (address >> 12)
        {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7: return g_cartridge->read(address); // read cartridge ROM
        case 0x8:
        case 0x9: return MemoryMap::g_vram[address & 0x1FFF];
        case 0xA:
        case 0xB: return g_cartridge->read(address); // read cartridge RAM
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
        default: unreachable();
        }
    }

    void write(Types::Address address, Types::Byte value)
    {
        if (g_cartridge == nullptr) throw NotCreated();

        switch (address >> 12)
        {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7: g_cartridge->write(address, value); break; // write cartridge ROM
        case 0x8:
        case 0x9: MemoryMap::g_vram[address & 0x1FFF] = value; break;
        case 0xA:
        case 0xB: g_cartridge->write(address, value); break; // write cartridge RAM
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
        default: unreachable();
        }
    }

}
