#include <cstdio>
#include <cstdlib>
#include <file_mapping.h>
#include <termios.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <iostream>
#include <vium.h>
#include <sys/stat.h>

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
  else if (c == 'i') { // transition to insert mode
    editor.transition_to_insert();
  }
  else if (c == ':') { // transition to command mode
    editor.transition_to_command();
  }
  // so there is always a way out -- remove this later
  else if (c == 'q') {
    editor.should_exit = true;
  }
}

void write_btext() {
  vium::save_cursor_pos();
  vium::set_cursor_bl();
  vium::clear_curr_line();
  vium::safe_write(editor.btext.c_str(), editor.btext.size());
  vium::restore_cursor_pos();
}

void insert_mode(char c) {
  if (c == vium::ESC) {
    editor.transition_to_normal();
  }
  else {
    vium::safe_write(&c, 1);
  }
}

void command_mode(char c) {
  if (c == vium::ESC) {
    editor.transition_to_normal();
  }
  else {
    editor.btext.push_back(c);
    vium::move_cursor_right(1);
  }
}

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cout << "Usage: vium [file]" << std::endl;
    return 1;
  }
  enable_raw_mode();

  // open file
  int read_fd = open(argv[1], O_RDONLY);

  struct stat file_info;
  if (fstat(read_fd, &file_info) == -1) {
    perror("fstat");
    std::cerr << "failed to get file information for passed in file: " << argv[1] << std::endl;
    close(read_fd);
    return 1;
  }

  if (!S_ISREG(file_info.st_mode)) {
    std::cerr << "second argument must be a regular file" << std::endl;
    close(read_fd);
    return 1;
  }

  // if file size is > 1mb don't open it
  if (file_info.st_size > 1'000'000) {
    std::cerr << "file must be < 1MB" << argv[1] << std::endl;
    close(read_fd);
    return 1;
  }

  file_mapping file_map(NULL, file_info.st_size, PROT_READ, MAP_PRIVATE, read_fd, 0);

  write_btext();
  char c;
  while (!editor.should_exit && read(STDIN_FILENO, &c, 1) == 1) {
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
    write_btext();
  }
  return 0;
}
