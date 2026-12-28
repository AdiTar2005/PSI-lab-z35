#!/bin/bash
set -e
cd "$(dirname "$0")"

port="${1:-8089}"

cc -Wextra -Werror -Wall main.c */*.c -o a.out

konsole --separate --hold --workdir "$PWD" -e ./a.out server "$port" &>/dev/null &

for _ in {1..50}; do
    [ -n "$(ss -Hltn "sport = :$port")" ] && break
    sleep 0.1
done

konsole --separate --hold --workdir "$PWD" -e ./a.out client "$port" &>/dev/null &
