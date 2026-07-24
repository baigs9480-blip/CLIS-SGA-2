# Question 4 - Commands, Outputs and Explanation

## Command 1
```bash
chmod +x log_monitor.sh run_demo.sh
```
I gave execute permission to the monitoring script and the demonstration script.

## Command 2
```bash
./run_demo.sh | tee output.txt
```
The demo adds new log entries while the monitor is running. All new entries appear on screen, and only lines containing `ERROR` are saved separately.

## Command 3
```bash
cat error_report.txt
```
This displays the separate report and confirms that it contains only the error messages.

## Pipeline used
```bash
tail -n 0 -F server.log 2>/dev/null | tee >(grep --line-buffered "ERROR" >> error_report.txt)
```

## Why the commands improve efficiency
- `tail -F` follows the file and displays lines added later.
- The pipe sends the live stream directly to the next command without creating an intermediate file.
- `tee` keeps the live entries visible while also sending a copy for filtering.
- `grep` selects only lines containing `ERROR`.
- `>>` appends matched errors to the report instead of replacing earlier entries.
- `2>/dev/null` suppresses unnecessary diagnostic output from `tail`.
