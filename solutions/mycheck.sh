#!/bin/bash
# Targeted compile check for only my assigned problems, mirroring check.sh logic.
cd "$(dirname "$0")"
lang="$1"
pass=0; fail=0; failed=()
mkdir -p /tmp/leetcheck_mine
NS="605 606 609 611 617 621 622 623 624 628 629 630 632 633 636"
case "$lang" in
  c)
    for n in $NS; do f="c/$n.c"; [ -e "$f" ] || continue
      if gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common "$f" 2>/tmp/leetcheck_mine/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_mine/err; fi
    done;;
  cpp)
    for n in $NS; do f="cpp/$n.cpp"; [ -e "$f" ] || continue
      if g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common "$f" 2>/tmp/leetcheck_mine/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_mine/err; fi
    done;;
  java)
    for n in $NS; do f="java/$n.java"; [ -e "$f" ] || continue
      if javac -d /tmp/leetcheck_mine "$f" 2>/tmp/leetcheck_mine/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_mine/err; fi
    done;;
  go)
    for n in $NS; do f="go/$n.go"; [ -e "$f" ] || continue
      if go vet "$f" 2>/tmp/leetcheck_mine/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_mine/err; fi
    done;;
  rust)
    for n in $NS; do f="rust/$n.rs"; [ -e "$f" ] || continue
      if grep -q 'struct Solution' "$f"; then
        grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/leetcheck_mine/shim.rs
      else
        cat rust/common/shim.rs > /tmp/leetcheck_mine/shim.rs
      fi
      cat /tmp/leetcheck_mine/shim.rs "$f" > /tmp/leetcheck_mine/shimmed.rs
      if rustc --edition 2021 --crate-type lib /tmp/leetcheck_mine/shimmed.rs -o /tmp/leetcheck_mine/out.rlib 2>/tmp/leetcheck_mine/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); cat /tmp/leetcheck_mine/err; fi
    done;;
  *) echo "usage: mycheck.sh {c|cpp|java|go|rust}"; exit 2;;
esac
echo "[$lang] pass=$pass fail=$fail"
[ ${#failed[@]} -gt 0 ] && printf 'FAILED: %s\n' "${failed[@]}"
[ $fail -eq 0 ]
