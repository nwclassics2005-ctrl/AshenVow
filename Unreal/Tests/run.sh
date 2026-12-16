#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
bin="$(mktemp)"
trap 'rm -f "$bin"' EXIT
${CXX:-c++} -std=c++20 -Wall -Wextra -Werror -pedantic -I ../Source/AshenVow/Public AshenRulesTests.cpp -o "$bin"
"$bin"
