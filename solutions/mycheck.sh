#!/bin/bash
# targeted check for worker files only
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
PROBS="969 970 971 972 973 974 975 976 977 993 994 995 996 997 998"
lang="$1"
mkdir -p /tmp/leetcheck
case "$lang" in
  c) for n in $PROBS; do f=c/$n.c; [ -e "$f" ] || continue
     if gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common "$f" 2>/tmp/leetcheck/err; then echo "ok $f"; else echo "FAIL $f"; cat /tmp/leetcheck/err; fi; done;;
  cpp) for n in $PROBS; do f=cpp/$n.cpp; [ -e "$f" ] || continue
     if g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common "$f" 2>/tmp/leetcheck/err; then echo "ok $f"; else echo "FAIL $f"; cat /tmp/leetcheck/err; fi; done;;
  java) for n in $PROBS; do f=java/$n.java; [ -e "$f" ] || continue
     if javac -d /tmp/leetcheck "$f" 2>/tmp/leetcheck/err; then echo "ok $f"; else echo "FAIL $f"; cat /tmp/leetcheck/err; fi; done;;
  go) for n in $PROBS; do f=go/$n.go; [ -e "$f" ] || continue
     if go vet "$f" 2>/tmp/leetcheck/err; then echo "ok $f"; else echo "FAIL $f"; cat /tmp/leetcheck/err; fi; done;;
  rust) for n in $PROBS; do f=rust/$n.rs; [ -e "$f" ] || continue
     if grep -q 'struct Solution' "$f"; then grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/leetcheck/shim.rs; else cat rust/common/shim.rs > /tmp/leetcheck/shim.rs; fi
     cat /tmp/leetcheck/shim.rs "$f" > /tmp/leetcheck/shimmed.rs
     if rustc --edition 2021 --crate-type lib /tmp/leetcheck/shimmed.rs -o /tmp/leetcheck/out.rlib 2>/tmp/leetcheck/err; then echo "ok $f"; else echo "FAIL $f"; cat /tmp/leetcheck/err; fi; done;;
esac
