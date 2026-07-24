# Screenshot Checklist

Take each screenshot from the same Windows browser/Codespaces terminal.
Keep the command and its output visible.

## `01_permissions.png`
```bash
chmod +x prepare_recovery_demo.sh
```

## `02_prepare.png`
```bash
./prepare_recovery_demo.sh | tee prepare_output.txt
```

## `03_recover.png`
```bash
vim -Nu NONE -n -es -r important.conf -c 'w! important_recovered.conf' -c 'qa!' 2>&1 | tee recovery_output.txt
```

## `04_compare.png`
```bash
diff -u important.conf important_recovered.conf | tee diff_output.txt || true
```

## `05_cleanup.png`
```bash
rm .important.conf.swp && echo "Swap file removed after recovery was checked." | tee cleanup_output.txt
```
