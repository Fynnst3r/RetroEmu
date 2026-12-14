#include "MemoryMap.hpp"
#include <cassert>

#define todo(msg) assert(false && "Todo:" msg)

Types::VRAM MemoryMap::_vram{};
Types::WRAM MemoryMap::_wram0{};
Types::WRAM MemoryMap::_wramX{};
Types::OAM MemoryMap::_oam{};
Types::IORegisters MemoryMap::_io{};
Types::HRAM MemoryMap::_hram{};
Types::IE MemoryMap::_ie{};

Types::Byte MemoryMap::read(Types::Address address)
{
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
    case 0x9: return MemoryMap::_vram[address & 0x1FFF];
    case 0xA:
    case 0xB: todo("External RAM");
    case 0xC: return MemoryMap::_wram0[address & 0x0FFF];
    case 0xD: return MemoryMap::_wramX[address & 0x0FFF];
    case 0xE: return MemoryMap::_wram0[address & 0x0FFF];
    case 0xF:
        if (address <= 0xFDFF) return MemoryMap::_wramX[address & 0x0FFF];
        if (address <= 0xFE9F) return MemoryMap::_oam[address & 0x00FF];
        if (address <= 0xFEFF) todo("Not usable, revision dependend");
        if (address <= 0xFF7F) return MemoryMap::_io[address & 0x007F];
        if (address <= 0xFFFE) return MemoryMap::_hram[address & 0x007F];
        return MemoryMap::_ie[0];
    default: assert(false && "unreachable");
    }
}

void MemoryMap::write(Types::Address address, Types::Byte value)
{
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
    case 0x9: MemoryMap::_vram[address & 0x1FFF] = value; break;
    case 0xA:
    case 0xB: todo("External RAM"); break;
    case 0xC: MemoryMap::_wram0[address & 0x0FFF] = value; break;
    case 0xD: MemoryMap::_wramX[address & 0x0FFF] = value; break;
    case 0xE: MemoryMap::_wram0[address & 0x0FFF] = value; break;
    case 0xF:
        if (address <= 0xFDFF)
            MemoryMap::_wramX[address & 0x0FFF] = value;
        else if (address <= 0xFE9F)
            MemoryMap::_oam[address & 0x00FF] = value;
        else if (address <= 0xFEFF)
            todo("Not usable, revision dependend");
        else if (address <= 0xFF7F)
            MemoryMap::_io[address & 0x007F] = value;
        else if (address <= 0xFFFE)
            MemoryMap::_hram[address & 0x007F] = value;
        else
            MemoryMap::_ie[0] = value;
        break;
    default: assert(false && "unreachable");
    }
}
