#include "kernel/types.h"
#include "user/user.h"
/*
Write a program that uses UNIX system calls to ''ping-pong'' a byte between two processes over a pair of pipes, one for each direction. The parent should send a byte to the child; the child should print "<pid>: received ping", where <pid> is its process ID, write the byte on the pipe to the parent, and exit; the parent should read the byte from the child, print "<pid>: received pong", and exit. Your solution should be in the file user/pingpong.c.
*/
int main() {
    int p[2];
    char a = 'x';

    //Create a new pipe and record the read and write file descriptor in the array p
    // [0] - Read fd
    // [1] - Write fd
    pipe(p);
    //Use fork to create a child
    //Spawn a child process that takes a copy of the parent open fd
    int new_process = fork();
    //Parent sends a byte to the child, child should print <pid> received ping
    // Process pid 0 is the CHILD
    if (new_process == 0) {
        // Calling read puts a process to sleep until another process calls write, this lets us enforce strict execution order
        read(p[0], &a, 1);
        printf("%d: received ping\n", getpid());
        exit(0);
    } else {
        //Parent send a byte to the child
        //Parent pauses here until child calls exit
        write(p[1], &a, 1);
        wait(0);
        printf("%d: received pong\n", getpid());
        exit(0);
    }
    exit(0);
}