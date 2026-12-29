#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
int main() {
  int pid = fork();
  if (pid == 0) { // child path
    close(STDOUT_FILENO);
    printf("child\n");
  } else { // parent path
    printf("parent, wait pid: %d\n", pid);
  }
}
// answer:
// printf on child process didnt print anything
