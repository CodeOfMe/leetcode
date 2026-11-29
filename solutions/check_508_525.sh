#!/bin/bash
# Targeted compile check for assigned problems 508-525 only
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
lang="$1"
nums="508 509 513 514 515 516 517 518 519 520 521 522 523 524 525"
pass=0; fail=0; failed=()
mkdir -p /tmp/leetcheck_508
for n in $nums; do
  case "$lang" in
    c) f="c/$n.c"; [ -e "$f" ] || continue
       if gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common "$f" 2>/tmp/leetcheck_508/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_508/err; fi;;
    cpp) f="cpp/$n.cpp"; [ -e "$f" ] || continue
       if g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common "$f" 2>/tmp/leetcheck_508/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_508/err; fi;;
    java) f="java/$n.java"; [ -e "$f" ] || continue
       if javac -d /tmp/leetcheck_508 "$f" 2>/tmp/leetcheck_508/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_508/err; fi;;
    go) f="go/$n.go"; [ -e "$f" ] || continue
       if go vet "$f" 2>/tmp/leetcheck_508/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_508/err; fi;;
    rust) f="rust/$n.rs"; [ -e "$f" ] || continue
       if grep -q 'struct Solution' "$f"; then grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/leetcheck_508/shim.rs; else cat rust/common/shim.rs > /tmp/leetcheck_508/shim.rs; fi
       cat /tmp/leetcheck_508/shim.rs "$f" > /tmp/leetcheck_508/shimmed.rs
       if rustc --edition 2021 --crate-type lib /tmp/leetcheck_508/shimmed.rs -o /tmp/leetcheck_508/out.rlib 2>/tmp/leetcheck_508/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_508/err; fi;;
  esac
done
echo "[$lang] pass=$pass fail=$fail"
[ ${#failed[@]} -gt 0 ] && printf 'FAILED: %s\n' "${failed[@]}"
