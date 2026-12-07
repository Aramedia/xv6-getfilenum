#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int main(void)
{
  int fd;

  // Remove any files left by previous tests.
  unlink("cycleA");
  unlink("cycleB");

  // Create two symbolic links pointing to each other.
  if(symlink("cycleB", "cycleA") < 0)
  {
    printf("FAIL: Could not create cycleA\n");
    exit(1);
  }

  if(symlink("cycleA", "cycleB") < 0)
  {
    printf("FAIL: Could not create cycleB\n");
    exit(1);
  }

  printf("Testing circular symbolic links...\n");
  printf("Attempting to open cycleA...\n");

  fd = open("cycleA", O_RDONLY);

  if(fd < 0)
  {
    printf("PASS: Circular symbolic link rejected\n");
  }
  else
  {
    printf("FAIL: Circular symbolic link opened\n");
    close(fd);
    exit(1);
  }

  unlink("cycleA");
  unlink("cycleB");

  exit(0);
}