#!/bin/bash
set -e
cd "$(dirname "$0")"

port="${1:-8089}"

cc -Wextra -Werror -Wall main.c */*.c -o a.out

if command -v konsole >/dev/null 2>&1; then
    term=(konsole --separate --hold --workdir "$PWD" -e)
elif command -v alacritty >/dev/null 2>&1; then
    term=(alacritty --hold --working-directory "$PWD" -e)
else
    echo "ERROR: neither konsole nor alacritty found" >&2
    exit 1
fi

"${term[@]}" ./a.out server "$port" &>/dev/null &

for _ in {1..50}; do
    [ -n "$(ss -Hltn "sport = :$port")" ] && break
    sleep 0.1
done

"${term[@]}" ./a.out client "$port" &>/dev/null &
