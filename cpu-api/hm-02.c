#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
int main() {
  printf("hello world\n");
  mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;
  int fd = open("hm-02.txt", O_RDWR | O_CREAT, mode);
  int pid = fork();
  if (pid == 0) { // child path
    char *childStr = "this is child writing\n";
    write(fd, childStr, strlen(childStr));
    printf("hello from child\n");
  } else { // parent path
    char *parentStr = "this is parent writing\n";
    write(fd, parentStr, strlen(parentStr));
    printf("hello from parent\n");
  }
}
// answer:
// parent write to the file first then child, havent found any inconsistentcy in
// terms of writing order i.e its always parent write first
