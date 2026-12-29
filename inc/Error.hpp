#ifndef ERROR_HPP
# include <exception>

class NotCreated : std::exception
{
  public:
    [[nodiscard]] const char *what() const noexcept override
    {
        return "MemoryMap is not created yet, call `MemoryMap::create` first";
    }
};

class FailedToOpen : std::exception
{
  public:
    [[nodiscard]] const char *what() const noexcept override { return "Failed to open file"; }
};

class UnknownRamSize : std::exception
{
  public:
    [[nodiscard]] const char *what() const noexcept override
    {
        return "Unknown value for field `ram size` in cartridge header";
    }
};

class UnknownRomSize : std::exception
{
  public:
    [[nodiscard]] const char *what() const noexcept override
    {
        return "Unknown value for field `rom size` in cartridge header";
    }
};

#endif
