#include <stdio.h>
#include <unistd.h>
int main() {
  printf("hello world\n");
  int x = 100;
  int pid = fork();
  if (pid == 0) { // child path
    x = 200;
    printf("hello from child, x: %d\n", x);
  } else { // parent path
    printf("hello from parent, x: %d\n", x);
  }
}
// answer:
// the on the fork will copy to its own address space, and change on x's value
// on parent process wont corrupt value on child process, and vice versa
