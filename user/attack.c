#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

#define PGSIZE 4096

int
main(int argc, char *argv[])
{
  char *p = sbrk(PGSIZE * 64);

  // force page allocation
  p[0] = 1;

  // scan both pages at fixed offset 32
  for (int base = 0; base < PGSIZE * 2; base += PGSIZE) {
    char *candidate = p + base + 32;

    write(2, candidate, 8);
    write(2, "\n", 1);
    exit(0);
  }

  exit(1);
}
