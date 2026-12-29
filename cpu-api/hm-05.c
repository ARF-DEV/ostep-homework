#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
int main() {
  int pid = fork();
  if (pid == 0) { // child path
    printf("child, wait pid: %d\n", pid);
  } else { // parent path
    int pid = wait(NULL);
    printf("parent, wait pid: %d\n", pid);
  }
}
// answer:
// wait in parent path will result in parent waiting for the child process to
// finish wait in child will result in an error (No child processes)
