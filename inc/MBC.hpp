#ifndef MBC_HPP

# include <cstring>
# include "MemoryMap.hpp"

using MemoryMap::Types::Address;
using MemoryMap::Types::Byte;
using MemoryMap::Types::ByteArray;
using MemoryMap::Types::KiB;

struct Mem
{
    Mem(unsigned short rambanks, unsigned short rombanks, unsigned short wrambanks)
    {
        ram = new ByteArray<Mem::RamBankSize>[rambanks];
        rom = new ByteArray<Mem::RomBankSize>[rombanks];
        wram = new ByteArray<Mem::WRamBankSize>[wrambanks];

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
        if (address >= 0x8000) return 0xFF;
        return this->_mem.rom[address / Mem::RamBankSize][address % Mem::RamBankSize];
    }

    virtual void write(Address address, Byte value) override
    {
        if (address >= 0x8000) return;
        this->_mem.rom[address / Mem::RamBankSize][address % Mem::RamBankSize] = value;
    }
};

#endif
