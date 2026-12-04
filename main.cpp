#include <cstdlib>
#include <string>
#include <string_view>
#include <termios.h>
#include <unistd.h>
#include <iostream>

termios old_mode;

const std::string ESC = "\x1b";
const std::string RESET = "\x1b[0m";

const std::string set_ansi_reset(const std::string& ansi_code) {
  return ESC + ansi_code + RESET;
}

void restore_old_mode() { 
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_mode);
}

void enable_raw_mode() { 
  if (tcgetattr(STDIN_FILENO, &old_mode) == -1) {
    std::exit(1);
  }
  std::atexit(restore_old_mode);
  termios raw_mode = old_mode;
  cfmakeraw(&raw_mode);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_mode);
}

int main() {
  enable_raw_mode();
  char c;
  while (read(STDIN_FILENO, &c, 1) == 1 && c != 'q') {
    if (c == 'c') {
      std::cout << set_ansi_reset("[2J") << std::flush;
    }
    else {
      std::cout << c << std::flush;
    }
  }
  return 0;
}
