# Question 5 - Recovery Commands and Explanation

## Command 1
```bash
chmod +x prepare_recovery_demo.sh
```
I gave execute permission to the script used to create a small recovery example.

## Command 2
```bash
./prepare_recovery_demo.sh | tee prepare_output.txt
```
The script creates a configuration file, adds an unsaved line in Vim, and then simulates a crash. Vim leaves a swap file that can be used for recovery.

## Command 3
```bash
vim -Nu NONE -n -es -r important.conf -c 'w! important_recovered.conf' -c 'qa!' 2>&1 | tee recovery_output.txt
```
This opens Vim in recovery mode and saves the recovered content under a different filename. Keeping the original unchanged makes comparison safer.

## Command 4
```bash
diff -u important.conf important_recovered.conf | tee diff_output.txt || true
```
The comparison shows the unsaved line that was restored from the swap file.

## Command 5
```bash
rm .important.conf.swp && echo "Swap file removed after recovery was checked." | tee cleanup_output.txt
```
I removed the stale swap file only after checking the recovered file.

## Useful Vim settings
```vim
set swapfile
set backup
set writebackup
set undofile
```
These settings provide swap recovery, a previous saved copy, safer writing, and persistent undo history.
