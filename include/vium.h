#include <cstdint>
#include <cstdio>
#include <string>
#include <iostream>
#include <unistd.h>

namespace vium {
  constexpr char ESC = '\x1b';
  constexpr uint8_t CURSOR_POS_RCV_BUF_SIZE = 32;

  enum class modes : uint8_t{
    NORMAL = 0,
    INSERT = 1,
    COMMAND = 2
  };

  struct state {
    modes mode;
    std::string btext;
    std::string command;
    bool should_exit;
    int cursor_row;
    int cursor_col;
    state() :
      mode{modes::NORMAL},
      btext{},
      should_exit{false},
      cursor_row{},
      cursor_col{}
    {}
  };


  // write to stdout with error handling
  inline void safe_write(const char* buf, size_t n) {
    size_t remaining = n;
    while (remaining > 0) {
      int bytes_written = write(STDOUT_FILENO, buf, remaining);
      if (bytes_written <= 0) {
        std::exit(1);
      }
      remaining -= bytes_written;
      buf += bytes_written;
    }
  }

  inline void push(const std::string& ansi_code) {
    // const std::string tstring = "\x1b" + ansi_code + "\x1b[0m";
    const std::string tstring = "\x1b" + ansi_code;
    safe_write(tstring.c_str(), tstring.size());
  }

  inline void get_cursor_pos(int* row, int* col) {
    safe_write("\x1b[6n", 4);
    char buf[CURSOR_POS_RCV_BUF_SIZE];
    char c = '\0';
    int read_idx = 0;
    while (c != 'R') {
      int bytes_read = read(STDIN_FILENO, &c, 1);
      if (bytes_read != 1) {
        std::exit(1);
      }
      buf[read_idx] = c;
      read_idx++;
    }
    buf[read_idx] = '\0';
    if (sscanf(buf, "\x1b[%d;%dR", row, col) != 2) {
      std::exit(1);
    }
  }
}
