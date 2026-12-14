#pragma once

#include <cstdint>

class Cpu
{
  private:
    // general purpose registers
    uint8_t _a, _b, _c, _d, _e, _h, _l;

    // program counter
    uint16_t _pc;
    // stack pointer
    uint16_t _sp;

    /// @brief master clock, system clock is 1/4 the frequency of Master Clock.
    /// @details in MHz, This is the DMG speed (OG GAMEBOY) GBC is
    /// up to 8.388608 MHz
    static constexpr float clockSpeed = 4.194304;

  public:
    Cpu();
    ~Cpu();
};
