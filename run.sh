#!/usr/bin/env bash
# Compile and run one C++ file, or all .cpp files in a directory as one program.
#
#   ./run.sh <file.cpp | directory> [extra clang++ flags...]
#
# Extra flags come after the defaults, so they override them:
#   ./run.sh hello_world.cpp -std=c++17 -O2
set -euo pipefail

if [[ $# -lt 1 ]]; then
    echo "usage: $0 <file.cpp | directory> [extra clang++ flags...]" >&2
    exit 2
fi

target=$1
shift

if [[ -d $target ]]; then
    shopt -s nullglob
    sources=("${target%/}"/*.cpp)
    name=$(basename "$(cd "$target" && pwd)")
elif [[ -f $target && $target == *.cpp ]]; then
    sources=("$target")
    name=$(basename "$target" .cpp)
else
    echo "error: not a .cpp file or directory: $target" >&2
    exit 2
fi

if [[ ${#sources[@]} -eq 0 ]]; then
    echo "error: no .cpp files in $target" >&2
    exit 2
fi

build_dir="$(cd "$(dirname "$0")" && pwd)/build"
mkdir -p "$build_dir"

clang++ -std=c++20 -O0 -g -Wall -Wextra -Wconversion \
    -fsanitize=address,undefined \
    "${sources[@]}" -o "$build_dir/$name" "$@"

"$build_dir/$name"
