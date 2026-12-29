#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
int main() {
  int pid = fork();
  if (pid == 0) { // child path
    printf("child\n");
    // execl("/bin/ls", "ls", "-la", NULL);
    // execle("/bin/ls", "ls", "-la", NULL);
    execv("ls", (char *const[]){"ls", "-la", NULL});
    // char *const argv[] = {"ls", "-la", NULL};
    // execv("/bin/ls", argv);
    // execvp("go", (char *const[]){"ls", "-la"});
  } else { // parent path
    // wait(NULL);
    // sleep(1);
    waitpid(pid, NULL, 0);
    printf("parent\n");
  }
}
// answer:
// l, v, e, p
// l uses variadic values for the argv
// v uses vector / array for the argv
// p search the file using PATH if the filepath provided didnt have shash (/)
// character
// e can be use if u want to create a new process with a different environment
// this different version of the same operation exists to support different
// cases, giving user more options over how they want to use the API
