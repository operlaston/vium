#include <cstdint>
#include <string>
#include <iostream>

namespace vium {
  constexpr char ESC = '\x1b';

  enum class modes : uint8_t{
    NORMAL = 0,
    INSERT = 1,
    COMMAND = 2
  };

  struct state {
    modes mode;
    std::string btext;
    bool should_exit;
    state() :
      mode{modes::NORMAL},
      btext{},
      should_exit{false}
    {

    }
  };

  inline void push(const std::string& ansi_code) {
    std::cout << "\x1b" + ansi_code + "\x1b[0m" << std::flush;
  }

}
