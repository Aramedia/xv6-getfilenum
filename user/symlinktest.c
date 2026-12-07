#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int main(void)
{
  int fd;

  fd = open("target", O_CREATE | O_RDWR);
  write(fd, "hello", 5);
  close(fd);

  symlink("target", "link");

  fd = open("link", O_RDONLY);

  if(fd >= 0)
  {
    printf("open through symlink succeeded\n");
    close(fd);
  }
  else
  {
    printf("open through symlink failed\n");
  }

  exit(0);
}