#include <cstdint>

namespace Input
{
    constexpr uint8_t Buttons = 0b00100000;
    constexpr uint8_t Direction = 0b00010000;

    constexpr uint8_t Start = 0b00001000;
    constexpr uint8_t Select = 0b00000100;
    constexpr uint8_t A = 0b00000010;
    constexpr uint8_t B = 0b00000001;

    constexpr uint8_t Down = Start;
    constexpr uint8_t Up = Select;
    constexpr uint8_t Right = A;
    constexpr uint8_t Left = B;

    void start_pressed();
    void select_pressed();
    void a_pressed();
    void b_pressed();
    void up_pressed();
    void down_pressed();
    void left_pressed();
    void right_pressed();
}
