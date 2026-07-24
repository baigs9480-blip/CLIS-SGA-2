# Question 1 - Commands, Outputs and Explanation

## Command 1
```bash
chmod +x sample_setup.sh duplicate_backup.sh
```
I gave execute permission to both shell scripts so Linux can run them directly.

## Command 2
```bash
./sample_setup.sh | tee setup_output.txt
```
I created five sample submission files. Two pairs have the same content, which lets me test duplicate detection.

## Command 3
```bash
./duplicate_backup.sh submissions backup | tee output.txt
```
The script checks every file by its SHA-256 hash. It records duplicate files and copies only unique files to the backup folder.

## Command 4
```bash
cat report.txt
```
The report shows how many files were processed, how many were duplicates, and how many unique files were backed up.

## Command 5
```bash
cat duplicates.txt
```
This displays which files were duplicates of an earlier file.

## Command 6
```bash
find backup -type f | sort | tee backup_file_list.txt
```
This lists the files stored in the backup folder. Only unique submissions should appear here.

## Command 7
```bash
if [ -s errors.log ]; then cat errors.log; else echo "No errors were recorded."; fi
```
I checked the separate error file. A successful run should show that no errors were recorded.

## Why these Linux features were used
- `find` locates every submission file.
- `sha256sum` compares file contents instead of only comparing filenames.
- `cp` copies unique files into the backup folder.
- `>` creates or replaces a file, `>>` appends data, and `2>>` sends only error messages to `errors.log`.
- An associative array stores hashes already seen, so repeated content can be identified quickly.
