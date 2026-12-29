#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
int main() {
  int cpid = fork();
  if (cpid == 0) { // child path

    int filedes[2];
    if (pipe(filedes) == -1) {
      printf("error");
      return -1;
    }

    int ccpid = fork();
    if (ccpid == 0) {    // child child
      close(filedes[0]); // close read file desc
      write(filedes[1], "hello world, from child child\n", 100);
      printf("child 2\n");
      close(filedes[1]);
    } else { // child
      waitpid(ccpid, NULL, 0);
      close(filedes[1]);
      printf("child 1, ccpid: %d\n", ccpid);
      char buf[100];
      read(filedes[0], buf, 100);
      printf("child 1, message from child child: %s\n", buf);
      close(filedes[0]);
    }
  } else { // parent path
    printf("root, pid: %d\n", cpid);
  }
}
// answer:
// printf on child process didnt print anything
