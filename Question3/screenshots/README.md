# Screenshot Checklist

Take each screenshot from the same Windows browser/Codespaces terminal.
Keep the command and its output visible.

## `01_compile.png`
```bash
gcc -Wall -Wextra employee_records.c -o employee_records 2>&1 | tee compile_output.txt
```

## `02_run.png`
```bash
./employee_records | tee output.txt
```

## `03_file_check.png`
```bash
ls -l employees.dat | tee file_check.txt
```
