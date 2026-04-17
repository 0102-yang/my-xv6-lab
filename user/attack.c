#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

int
main(int argc, char *argv[])
{
  const int pages = 20;
  char *mem = sbrk(pages * PGSIZE);

  if (mem == (char *)-1)
  {
    fprintf(2, "sbrk failed\n");
    exit(1);
  }

  for (int i = 0; i < pages; i++)
  {
    char *page_start = mem + i * PGSIZE;
    if (strcmp(page_start + 16, "This may help.") == 0)
    {
      printf("%s\n", page_start + 32);
      break;
    }
  }
}
