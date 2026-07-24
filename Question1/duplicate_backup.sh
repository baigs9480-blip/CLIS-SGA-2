#!/bin/bash

input_dir="${1:-submissions}"
backup_dir="${2:-backup}"
report_file="report.txt"
duplicate_file="duplicates.txt"
error_file="errors.log"

# Start with empty result files for every run.
: > "$report_file"
: > "$duplicate_file"
: > "$error_file"

# Store every error message separately.
exec 2>>"$error_file"

if [[ ! -d "$input_dir" ]]; then
    echo "Input directory '$input_dir' does not exist." >&2
    exit 1
fi

mkdir -p "$backup_dir"

declare -A seen_hashes
processed=0
duplicated=0
backed_up=0

while IFS= read -r -d '' file; do
    processed=$((processed + 1))

    hash=$(sha256sum "$file" | awk '{print $1}') || continue

    if [[ -n "${seen_hashes[$hash]+found}" ]]; then
        duplicated=$((duplicated + 1))
        echo "$file is a duplicate of ${seen_hashes[$hash]}" >> "$duplicate_file"
    else
        seen_hashes[$hash]="$file"
        relative_path="${file#"$input_dir"/}"
        destination="$backup_dir/$relative_path"
        mkdir -p "$(dirname "$destination")"

        if cp "$file" "$destination"; then
            backed_up=$((backed_up + 1))
        fi
    fi
done < <(find "$input_dir" -type f -print0 | sort -z)

{
    echo "Submission Processing Report"
    echo "Files processed: $processed"
    echo "Duplicate files: $duplicated"
    echo "Unique files backed up: $backed_up"
} > "$report_file"

echo "Processing completed."
cat "$report_file"
