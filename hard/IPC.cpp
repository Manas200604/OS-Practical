#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
#include<string.h>

int main(){
	int fd[2];
	pid_t pid;
	char message[] = "Hello From Parent Process";
	char buffer[100];
	
	pipe(fd);
	
	pid = fork();
	
	if(pid < 0){
		printf("Fork Failed");
	}
	else if(pid == 0){
		close(fd[1]);
		
		read(fd[0], buffer , sizeof(buffer));
		
		printf("\nChild prodess Received : %s",buffer);
		
		close(fd[0]);
		
		printf("\nChild Process Terminated !!!!");
		
	}
	else{
		close(fd[0]);
		
		write(fd[1], message,strlen(message) - 1);
		
		close(fd[1]);
		
		wait(NULL);
		
		printf("Parent Process: Child completed\n");
        printf("Parent Process Terminated\n");
	}
	return 0;
}


/*
================================================================================
1. THEORY: Inter-Process Communication (IPC) using Pipes
================================================================================
- IPC allows independent or related processes to exchange data and synchronize
  their actions.
- A Pipe (`pipe(fd)`) is a unidirectional (half-duplex) communication channel
  stored in kernel memory:
  * `fd[0]` is the Read End.
  * `fd[1]` is the Write End.
- `fork()` creates a child process that inherits the parent's file descriptors.
- To communicate from Parent -> Child:
  * Parent closes `fd[0]` (read end) and writes to `fd[1]`.
  * Child closes `fd[1]` (write end) and reads from `fd[0]`.
  * Parent calls `wait(NULL)` to wait for the child process to terminate
    (preventing a zombie process).

================================================================================
2. PSEUDO-CODE
================================================================================
1. Declare fd[2], pid, message, buffer.
2. Create pipe: pipe(fd).
3. Create child process: pid = fork().
4. If pid < 0: print "Fork Failed".
5. Else if pid == 0 (Child Process):
     close(fd[1])                   // Close unused write end
     read(fd[0], buffer, sizeof(buffer))
     print buffer
     close(fd[0])
6. Else (Parent Process):
     close(fd[0])                   // Close unused read end
     write(fd[1], message, length)
     close(fd[1])
     wait(NULL)                     // Wait for child to finish

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What do `fd[0]` and `fd[1]` represent in `pipe(fd)`?
    -> `fd[0]` is the read end, and `fd[1]` is the write end.
Q2. Why does the parent call `wait(NULL)`?
    -> To wait for the child process to finish and reap its exit status,
       avoiding a zombie process.
Q3. What is the difference between an unnamed pipe (`pipe()`) and a named pipe
    (FIFO)?
    -> Unnamed pipes only work between related processes (parent-child) and
       exist only in memory. Named pipes (FIFOs) have a path in the filesystem
       and can be used by unrelated processes.
Q4. What are other IPC mechanisms in OS?
    -> Shared Memory, Message Queues, Sockets, Signals, Semaphores.
================================================================================
*/
