#!/bin/bash
# Targeted compile check for assigned problems only
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
lang="$1"
nums="1240 1247 1248 1249 1250 1252 1253 1254 1255 1260 1261 1262 1263"
pass=0; fail=0; failed=()
mkdir -p /tmp/leetcheck2
for n in $nums; do
  case "$lang" in
    c) f="c/$n.c"; [ -e "$f" ] || continue
       if gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common "$f" 2>/tmp/leetcheck2/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck2/err; fi;;
    cpp) f="cpp/$n.cpp"; [ -e "$f" ] || continue
       if g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common "$f" 2>/tmp/leetcheck2/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck2/err; fi;;
    java) f="java/$n.java"; [ -e "$f" ] || continue
       if javac -d /tmp/leetcheck2 "$f" 2>/tmp/leetcheck2/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck2/err; fi;;
    go) f="go/$n.go"; [ -e "$f" ] || continue
       if go vet "$f" 2>/tmp/leetcheck2/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck2/err; fi;;
    rust) f="rust/$n.rs"; [ -e "$f" ] || continue
       if grep -q 'struct Solution' "$f"; then grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/leetcheck2/shim.rs; else cat rust/common/shim.rs > /tmp/leetcheck2/shim.rs; fi
       cat /tmp/leetcheck2/shim.rs "$f" > /tmp/leetcheck2/shimmed.rs
       if rustc --edition 2021 --crate-type lib /tmp/leetcheck2/shimmed.rs -o /tmp/leetcheck2/out.rlib 2>/tmp/leetcheck2/err; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck2/err; fi;;
  esac
done
echo "[$lang] pass=$pass fail=$fail"
[ ${#failed[@]} -gt 0 ] && printf 'FAILED: %s\n' "${failed[@]}"
