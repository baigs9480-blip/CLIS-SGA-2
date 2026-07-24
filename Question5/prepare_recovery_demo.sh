#!/bin/bash
set -e
rm -f important.conf important_recovered.conf .important.conf.swp
printf "server_port=8080\nmode=production\n" > important.conf

# Insert one unsaved line in Vim and stop the editor to simulate a crash.
(
    printf 'Gomax_clients=250\033' | timeout -s KILL 3s \
        script -q -c 'vim -u NONE -N important.conf' /dev/null
) >/dev/null 2>&1 || true

if [ -f .important.conf.swp ]; then
    echo "Simulated crash completed: .important.conf.swp was created."
else
    echo "Swap file was not created on this system."
    exit 1
fi
