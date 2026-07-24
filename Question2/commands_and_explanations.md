# Question 2 - Commands, Outputs and Explanation

## Command 1
```bash
gcc -Wall -Wextra process_monitor.c -o process_monitor 2>&1 | tee compile_output.txt
```
I compiled the C program with warning options enabled. No compiler message means the program compiled successfully.

## Command 2
```bash
./process_monitor | tee output.txt
```
The parent creates three child processes. Two finish normally, while the third simulates an unresponsive process and is terminated by signals.

## Command 3
```bash
pgrep -a -x process_monitor || echo "No process_monitor process remains."
```
I checked the process table after the program finished. The result confirms that the children were collected and no process was left running.

## How the program solves the problem
- `fork()` creates each child process.
- The parent stores the child PIDs so it can monitor each specific child.
- `waitpid(..., WNOHANG)` checks whether a child has finished without blocking the whole parent program.
- The parent first sends `SIGTERM` to request a clean termination.
- If the child still does not stop, the parent sends `SIGKILL`.
- Calling `waitpid()` after a child exits removes its process-table entry and prevents a zombie process.
