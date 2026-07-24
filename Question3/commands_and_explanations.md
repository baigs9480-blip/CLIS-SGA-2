# Question 3 - Commands, Outputs and Explanation

## Command 1
```bash
gcc -Wall -Wextra employee_records.c -o employee_records 2>&1 | tee compile_output.txt
```
I compiled the program and saved any compiler output in `compile_output.txt`.

## Command 2
```bash
./employee_records | tee output.txt
```
The program creates the file, writes three employee records, updates one record directly, and retrieves another record.

## Command 3
```bash
ls -l employees.dat | tee file_check.txt
```
This confirms that the data file was created and shows its size and permissions.

## How the system calls contribute
- `open()` creates or opens `employees.dat` and returns a file descriptor.
- `write()` stores the fixed-size employee records.
- `lseek()` moves directly to a selected record using its byte offset.
- `read()` retrieves a record from the required position.
- `close()` releases the file descriptor after the work is complete.

Because every record has the same size, the program can update or retrieve one record without rewriting the whole file.
