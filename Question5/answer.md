# Question 5 - vi/Vim Recovery Mechanisms

## Swap files
Vim normally creates a swap file while a file is being edited. It contains recent editing information and is the main recovery source after a crash. Recovery can be started with `vim -r filename` or by selecting the recovery option when Vim reports an existing swap file.

## Undo history
Undo history lets the user reverse earlier changes. Normal undo history may disappear when the editor closes, but `set undofile` keeps undo information between sessions. It is useful, although a crash may happen before the newest undo data is written.

## Registers
Registers store copied, deleted, or changed text. They may help recover a small section during the same editing session, but they are not dependable after a full system crash.

## Backup files
A backup file such as `filename~` keeps the previous saved version. It is valuable if the current file becomes damaged or is overwritten, but it usually does not contain the newest unsaved work.

## Auto-recovery
Vim auto-recovery mainly depends on the swap file being updated during editing. It reduces data loss, but regular saving is still important because the very latest keystrokes may not have reached the swap file before the crash.

## Most reliable recovery strategy
The safest approach is to keep the swap file, recover with `vim -r filename`, and save the recovered text under a new filename. The original and recovered files should then be compared with `diff`. After the recovered copy is verified, it can replace the damaged file and the stale swap file can be deleted.

For future protection, swap files, backup files, `writebackup`, and persistent undo should be enabled together. The swap file gives the best chance of restoring unsaved changes, while the backup and undo files provide additional recovery options.
