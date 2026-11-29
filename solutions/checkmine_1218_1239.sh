#!/bin/bash
# 只检查本批次负责的题号，模仿 check.sh 的单文件编译方式
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
NS="1218 1219 1220 1221 1222 1223 1224 1227 1232 1233 1234 1235 1237 1238 1239"
mkdir -p /tmp/leetcheck_mine
lang="$1"
pass=0; fail=0; skip=0; failed=(); skipped=()
ext() { case "$1" in c) echo c;; cpp) echo cpp;; go) echo go;; java) echo java;; rust) echo rs;; esac; }
e=$(ext "$lang")
for n in $NS; do
  f="$lang/$n.$e"
  [ -e "$f" ] || { skip=$((skip+1)); skipped+=("$f"); continue; }
  case "$lang" in
    c) gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common "$f" 2>/tmp/leetcheck_mine/err && pass=$((pass+1)) || { fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck_mine/err; };;
    cpp) g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common "$f" 2>/tmp/leetcheck_mine/err && pass=$((pass+1)) || { fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck_mine/err; };;
    java) javac -d /tmp/leetcheck_mine "$f" 2>/tmp/leetcheck_mine/err && pass=$((pass+1)) || { fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck_mine/err; };;
    go) go vet "$f" 2>/tmp/leetcheck_mine/err && pass=$((pass+1)) || { fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck_mine/err; };;
    rust)
      if grep -q 'struct Solution' "$f"; then grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/leetcheck_mine/shim.rs
      else cat rust/common/shim.rs > /tmp/leetcheck_mine/shim.rs; fi
      cat /tmp/leetcheck_mine/shim.rs "$f" > /tmp/leetcheck_mine/shimmed.rs
      rustc --edition 2021 --crate-type lib /tmp/leetcheck_mine/shimmed.rs -o /tmp/leetcheck_mine/out.rlib 2>/tmp/leetcheck_mine/err && pass=$((pass+1)) || { fail=$((fail+1)); failed+=("$f"); [ -n "${VERBOSE:-}" ] && cat /tmp/leetcheck_mine/err; };;
  esac
done
echo "[$lang] pass=$pass fail=$fail skip=$skip"
[ ${#failed[@]} -gt 0 ] && printf 'FAILED: %s\n' "${failed[@]}"
[ ${#skipped[@]} -gt 0 ] && printf 'SKIP: %s\n' "${skipped[@]}"
[ $fail -eq 0 ]
