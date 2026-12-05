#include <cstdlib>
#include <termios.h>
#include <unistd.h>
#include <iostream>
#include <vium.h>

termios old_term_mode;
vium::state editor;

void restore_old_term_mode() { 
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_term_mode);
}

void enable_raw_mode() { 
  if (tcgetattr(STDIN_FILENO, &old_term_mode) == -1) {
    std::exit(1);
  }
  std::atexit(restore_old_term_mode);
  termios raw_mode = old_term_mode;
  cfmakeraw(&raw_mode);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_mode);
}

void normal_mode(char c) {
  if (c == 'j') {
    // move cursor down 1 line
    vium::push("[1B");
  }
  else if (c == 'k') {
    // move cursor up 1 line
    vium::push("[1A");
  }
  else if (c == 'h') {
    // move cursor left 1 line
    vium::push("[1D");
  }
  else if (c == 'l') {
    // move cursor right 1 line
    vium::push("[1C");
  }
  else if (c == 'i') {
    editor.mode = vium::modes::INSERT;
  }
  else if (c == ':') {
    editor.mode = vium::modes::COMMAND;
    editor.btext = ":";
  }
  // so there is always a way out -- remove this later
  else if (c == 'q') {
    editor.should_exit = true;
  }
}

void insert_mode(char c) {
  if (c == 'c') {
    // clear screen
    vium::push("[2J");
  }
  else {
    std::cout << c << std::flush;
  }
}

void command_mode(char c) {
  if (c == '\r') { // enter pressed
    // TODO: execute the command
  }
  else {
    editor.btext.push_back(c);
  }
}

void update_btext() {
  switch (editor.mode) {
    case vium::modes::NORMAL:
      editor.btext = "-- NORMAL --";
      break;
    case vium::modes::INSERT:
      editor.btext = "-- INSERT --";
      break;
    case vium::modes::COMMAND:
      // do nothing since the btext should already be set properly
      break;
  }
  // TODO: write the btext (bottom text) to the bottom of the screen
}

int main() {
  enable_raw_mode();
  editor.mode = vium::modes::NORMAL;
  char c;
  while (read(STDIN_FILENO, &c, 1) == 1 && !editor.should_exit) {
    // esc should always reset the mode to normal
    if (c == vium::ESC) {
      editor.mode = vium::modes::NORMAL;
      continue;
    }

    // consume c based on the mode
    switch (editor.mode) {
      case vium::modes::NORMAL:
        normal_mode(c);
        break;
      case vium::modes::INSERT:
        insert_mode(c);
        break;
      case vium::modes::COMMAND:
        command_mode(c);
        break;
      default:
        normal_mode(c);
    }
  }
  return 0;
}
