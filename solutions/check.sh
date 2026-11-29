#!/bin/bash
# 逐文件编译检查，模仿 LeetCode 的编译方式（每个题一个编译单元）
cd "$(dirname "$0")"
lang="$1"
pass=0; fail=0; failed=()
mkdir -p /tmp/leetcheck
case "$lang" in
  c)
    for f in c/*.c; do [ -e "$f" ] || continue
      if gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common "$f" 2>/tmp/leetcheck/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
    done;;
  cpp)
    for f in cpp/*.cpp; do [ -e "$f" ] || continue
      if g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common "$f" 2>/tmp/leetcheck/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
    done;;
  java)
    for f in java/*.java; do [ -e "$f" ] || continue
      if javac -d /tmp/leetcheck "$f" 2>/tmp/leetcheck/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
    done;;
  go)
    for f in go/*.go; do [ -e "$f" ] || continue
      if go vet "$f" 2>/tmp/leetcheck/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
    done;;
  rust)
    for f in rust/*.rs; do [ -e "$f" ] || continue
      # 状态类题会自己定义 struct Solution，避免与 shim 重复定义
      if grep -q 'struct Solution' "$f"; then
        grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/leetcheck/shim.rs
      else
        cat rust/common/shim.rs > /tmp/leetcheck/shim.rs
      fi
      cat /tmp/leetcheck/shim.rs "$f" > /tmp/leetcheck/shimmed.rs
      if rustc --edition 2021 --crate-type lib /tmp/leetcheck/shimmed.rs -o /tmp/leetcheck/out.rlib 2>/tmp/leetcheck/err; then pass=$((pass+1))
      else fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck/err; fi
    done;;
  *) echo "usage: check.sh {c|cpp|java|go|rust}"; exit 2;;
esac
echo "[$lang] pass=$pass fail=$fail"
[ ${#failed[@]} -gt 0 ] && printf 'FAILED: %s\n' "${failed[@]}"
[ $fail -eq 0 ]
