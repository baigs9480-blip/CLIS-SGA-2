#!/bin/bash

rm -f server.log error_report.txt
touch server.log error_report.txt

# Stop the continuous monitor automatically after a short demonstration.
timeout 8s ./log_monitor.sh server.log error_report.txt &
monitor_pid=$!

sleep 1
echo "INFO Server started" >> server.log
sleep 1
echo "ERROR Database connection failed" >> server.log
sleep 1
echo "WARNING High memory usage" >> server.log
sleep 1
echo "ERROR Request timeout" >> server.log
sleep 1
echo "INFO Server recovered" >> server.log

wait "$monitor_pid" 2>/dev/null || true

echo
echo "Saved ERROR report:"
cat error_report.txt
