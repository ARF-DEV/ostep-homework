#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
int main() {
  printf("hello world\n");
  int pid = fork();
  if (pid == 0) { // child path
    printf("hello\n");
  } else { // parent path
    // wait(NULL);
    // sleep(1);
    waitpid(pid, NULL, 0);
    printf("goodbye\n");
  }
}
// answer:
// using waitpid
