#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
int main() {
  int pid = fork();
  if (pid == 0) { // child path
    printf("child\n");
  } else { // parent path
    int wpid = waitpid(pid, NULL, 0);
    printf("parent, wait pid: %d\n", pid);
  }
}
// answer:
// waitpid useful if u want to wait for specific child process and just any
// child process
