#!/bin/bash

log_file="${1:-server.log}"
report_file="${2:-error_report.txt}"

touch "$log_file" "$report_file"

tail -n 0 -F "$log_file" 2>/dev/null | \
    tee >(grep --line-buffered "ERROR" >> "$report_file")
