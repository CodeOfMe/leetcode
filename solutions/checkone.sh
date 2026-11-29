#!/bin/bash
# Verify a single problem number across all 5 languages (only files that exist).
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
n="$1"
mkdir -p /tmp/leetcheck
ok=0; fail=0; miss=()
[ -f c/$n.c ] && { gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common c/$n.c 2>/tmp/leetcheck/e && echo "C ok" || { echo "C FAIL"; cat /tmp/leetcheck/e; fail=$((fail+1)); } } || miss+=("c")
[ -f cpp/$n.cpp ] && { g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common cpp/$n.cpp 2>/tmp/leetcheck/e && echo "CPP ok" || { echo "CPP FAIL"; cat /tmp/leetcheck/e; fail=$((fail+1)); } } || miss+=("cpp")
[ -f java/$n.java ] && { javac -d /tmp/leetcheck java/$n.java 2>/tmp/leetcheck/e && echo "JAVA ok" || { echo "JAVA FAIL"; cat /tmp/leetcheck/e; fail=$((fail+1)); } } || miss+=("java")
[ -f go/$n.go ] && { go vet go/$n.go 2>/tmp/leetcheck/e && echo "GO ok" || { echo "GO FAIL"; cat /tmp/leetcheck/e; fail=$((fail+1)); } } || miss+=("go")
[ -f rust/$n.rs ] && { cat rust/common/shim.rs rust/$n.rs > /tmp/leetcheck/shimmed.rs && rustc --edition 2021 --crate-type lib /tmp/leetcheck/shimmed.rs -o /tmp/leetcheck/out.rlib 2>/tmp/leetcheck/e && echo "RUST ok" || { echo "RUST FAIL"; cat /tmp/leetcheck/e; fail=$((fail+1)); } } || miss+=("rust")
echo "[$n] fail=$fail missing=${miss[*]}"
