#ifndef MBC_HPP

# include <cstring>
# include "MemoryMap.hpp"
# include "Utils.hpp"

using MemoryMap::Types::Address;
using MemoryMap::Types::Byte;
using MemoryMap::Types::ByteArray;
using MemoryMap::Types::KiB;

struct Mem
{
    Mem(unsigned short rambanks, unsigned short rombanks, unsigned short wrambanks) :
        ram(new ByteArray<Mem::RamBankSize>[rambanks]),
        rom(new ByteArray<Mem::RomBankSize>[rombanks]),
        wram(new ByteArray<Mem::WRamBankSize>[wrambanks]),
        rambank_amount(rambanks),
        rombank_amount(rombanks),
        wrambank_amount(wrambanks)
    {
        for (auto i = 0; i < rombanks; i++)
        {
            std::memset(rom, 0xFF, Mem::RomBankSize);
        }
    }

    ~Mem()
    {
        delete[] ram;
        delete[] rom;
        delete[] wram;
    }

    constexpr static Address RamBankSize = 0x4000;
    constexpr static Address RomBankSize = 0x2000;
    constexpr static Address WRamBankSize = 0x1000;

    ByteArray<Mem::RamBankSize> *ram;
    ByteArray<Mem::RomBankSize> *rom;
    ByteArray<Mem::WRamBankSize> *wram;

    unsigned short rambank_amount;
    unsigned short rombank_amount;
    unsigned short wrambank_amount;
};

// https://gbdev.io/pandocs/MBCs.html
class MBC
{
  public:
    MBC() = default;
    virtual ~MBC() = default;

    virtual Byte read(Address address) = 0;
    virtual void write(Address address, Byte value) = 0;

    [[nodiscard]] virtual const ByteArray<Mem::RamBankSize> *getRam() const = 0;
    [[nodiscard]] virtual const ByteArray<Mem::RomBankSize> *getRom() const = 0;
    [[nodiscard]] virtual const ByteArray<Mem::WRamBankSize> *getWRam() const = 0;
    [[nodiscard]] virtual unsigned short getRamBankAmount() const = 0;
    [[nodiscard]] virtual unsigned short getRomBankAmount() const = 0;
    [[nodiscard]] virtual unsigned short getWRamBankAmount() const = 0;
};

class DefaultMBC : public MBC
{
  public:
    DefaultMBC(unsigned short rambanks, unsigned short rombanks, unsigned short wrambanks) :
        _mem(rambanks, rombanks, wrambanks) { };

    [[nodiscard]] virtual const ByteArray<Mem::RamBankSize> *getRam() const override
    {
        return _mem.ram;
    }

    [[nodiscard]] virtual const ByteArray<Mem::RomBankSize> *getRom() const override
    {
        return _mem.rom;
    }

    [[nodiscard]] virtual const ByteArray<Mem::WRamBankSize> *getWRam() const override
    {
        return _mem.wram;
    }

    [[nodiscard]] unsigned short getRamBankAmount() const override { return _mem.rambank_amount; }

    [[nodiscard]] virtual unsigned short getRomBankAmount() const override
    {
        return _mem.rombank_amount;
    }

    [[nodiscard]] virtual unsigned short getWRamBankAmount() const override
    {
        return _mem.wrambank_amount;
    }

  protected:
    Mem _mem;
};

// Not sure about that class, it is really unclear for me what to do,
// but it has to stay like this for now
// https://gbdev.io/pandocs/nombc.html
class NoMBC : public DefaultMBC
{
  public:
    ~NoMBC() = default;
    NoMBC(unsigned short rambanks, unsigned short rombanks, unsigned short wrambanks) :
        DefaultMBC(rambanks, rombanks, wrambanks) { };

    virtual Byte read(Address address) override
    {
        switch (address >> 12)
        {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3: return this->_mem.rom[0][address % Mem::RamBankSize];
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
            if (this->getRomBankAmount() < 2) return 0xFF; // open bus, not sure what to return here
            return this->_mem.rom[1][address % Mem::RamBankSize];
        case 0xA:
        case 0xB:
            if (this->getRamBankAmount() < 1) return 0xFF; // open bus, not sure what to return here
            return this->_mem.ram[1][address % Mem::RamBankSize];
        default:
            // this should onlz be called from a controlled environment where
            // the other possibilitzies are filtered out already
            // see: MemoryMap::read
            unreachable();
        }
    }

    virtual void write(Address address, Byte value) override
    {
        switch (address >> 12)
        {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3: this->_mem.rom[0][address % Mem::RamBankSize] = value; break;
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
            if (this->getRomBankAmount() < 2) return; // open bus, not sure if just ignored or crash
            this->_mem.rom[1][address % Mem::RamBankSize] = value;
            break;
        case 0xA:
        case 0xB:
            if (this->getRamBankAmount() < 1) return; // open bus, not sure if just ignored or crash
            this->_mem.ram[1][address % Mem::RamBankSize] = value;
            break;
        default:
            // this should onlz be called from a controlled environment where
            // the other possibilitzies are filtered out already
            // see: MemoryMap::write
            unreachable();
        }
    }
};

#endif
