#!/bin/bash
# Targeted compile check for a list of problem numbers across all 5 languages.
# Usage: ./mycheck.sh 551 552 553 ...
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
mkdir -p /tmp/leetcheck
pass=0; fail=0; failed=()
for n in "$@"; do
  if [ -e "c/$n.c" ]; then
    if gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common "c/$n.c" 2>/tmp/leetcheck/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("c/$n.c"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
  fi
  if [ -e "cpp/$n.cpp" ]; then
    if g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common "cpp/$n.cpp" 2>/tmp/leetcheck/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("cpp/$n.cpp"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
  fi
  if [ -e "go/$n.go" ]; then
    if go vet "go/$n.go" 2>/tmp/leetcheck/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("go/$n.go"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
  fi
  if [ -e "java/$n.java" ]; then
    if javac -d /tmp/leetcheck "java/$n.java" 2>/tmp/leetcheck/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("java/$n.java"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
  fi
  if [ -e "rust/$n.rs" ]; then
    if grep -q 'struct Solution' "rust/$n.rs"; then grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/leetcheck/shim.rs; else cat rust/common/shim.rs > /tmp/leetcheck/shim.rs; fi
    cat /tmp/leetcheck/shim.rs "rust/$n.rs" > /tmp/leetcheck/shimmed.rs
    if rustc --edition 2021 --crate-type lib /tmp/leetcheck/shimmed.rs -o /tmp/leetcheck/out.rlib 2>/tmp/leetcheck/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("rust/$n.rs"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
  fi
done
echo "mycheck pass=$pass fail=$fail"
[ ${#failed[@]} -gt 0 ] && printf 'FAILED: %s\n' "${failed[@]}"
[ $fail -eq 0 ]
