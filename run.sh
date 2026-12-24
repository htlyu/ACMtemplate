#!/usr/bin/env bash
# ./run.sh path/to/a.cpp 3s，默认从同名 .in 读取，也可用第三个参数指定输入。
set -euo pipefail
root=$(cd -- "$(dirname -- "$0")" && pwd)
src=${1:-a.cpp}
limit=${2:-1s}
input=${3:-${src%.cpp}.in}
bin=$(mktemp "${TMPDIR:-/tmp}/acm-run.XXXXXXXX")
trap 'rm -- "$bin"' EXIT
"${CXX:-g++}" -std=gnu++20 -I"$root" -Wall -Wextra -O1 -g1 -fno-omit-frame-pointer \
    -fsanitize=address,undefined -fno-sanitize-recover=all -fno-pie -no-pie \
    "$src" -o "$bin"
time timeout "$limit" "$bin" < "$input"
