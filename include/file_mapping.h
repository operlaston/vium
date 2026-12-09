#include <cstdio>
#include <cstdlib>
#include <sys/mman.h>

struct file_mapping {
  void *contents_;
  size_t len_;
  file_mapping(void *addr, size_t len, int prot, int flags, int fd, off_t offset) :
    contents_{mmap(addr, len, prot, flags, fd, offset)},
    len_(len)
  {
    if (contents_ == MAP_FAILED) {
      perror("mmap");
      std::exit(1);
    }
  }

  file_mapping(const file_mapping&) = delete;
  file_mapping& operator=(const file_mapping&) = delete;
  file_mapping(file_mapping&&) = delete;
  file_mapping& operator=(file_mapping&&) = delete;

  ~file_mapping() {
    if (munmap(contents_, len_) < 0) {
      perror("munmap");
    }
  }
};
