# Screenshot Checklist

Take each screenshot from the same Windows browser/Codespaces terminal.
Keep the command and its output visible.

## `01_compile.png`
```bash
gcc -Wall -Wextra process_monitor.c -o process_monitor 2>&1 | tee compile_output.txt
```

## `02_run.png`
```bash
./process_monitor | tee output.txt
```

## `03_process_check.png`
```bash
pgrep -a -x process_monitor || echo "No process_monitor process remains."
```
