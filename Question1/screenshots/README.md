# Screenshot Checklist

Take each screenshot from the same Windows browser/Codespaces terminal.
Keep the command and its output visible.

## `01_permissions.png`
```bash
chmod +x sample_setup.sh duplicate_backup.sh
```

## `02_sample_files.png`
```bash
./sample_setup.sh | tee setup_output.txt
```

## `03_run_script.png`
```bash
./duplicate_backup.sh submissions backup | tee output.txt
```

## `04_report.png`
```bash
cat report.txt
```

## `05_duplicates.png`
```bash
cat duplicates.txt
```

## `06_backup_list.png`
```bash
find backup -type f | sort | tee backup_file_list.txt
```

## `07_error_log.png`
```bash
if [ -s errors.log ]; then cat errors.log; else echo "No errors were recorded."; fi
```
