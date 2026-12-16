#include "Input.hpp"
#include "MemoryMap.hpp"

void Input::start_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Buttons | Input::Start);
}

void Input::select_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Buttons | Input::Select);
}

void Input::a_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Buttons | Input::A);
}

void Input::b_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Buttons | Input::B);
}

void Input::up_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Direction | Input::Up);
}

void Input::down_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Direction | Input::Down);
}

void Input::left_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Direction | Input::Left);
}

void Input::right_pressed()
{
    MemoryMap::write(MemoryMap::Addresses::JOYP, Input::Direction | Input::Right);
}
