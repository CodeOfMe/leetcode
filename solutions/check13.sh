#!/bin/bash
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
mkdir -p /tmp/mine13
pass=0; fail=0
for n in "$@"; do
  [ -f c/$n.c ] && { gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common c/$n.c 2>/tmp/mine13/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "C-FAIL $n"; cat /tmp/mine13/err; }; }
  [ -f cpp/$n.cpp ] && { g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common cpp/$n.cpp 2>/tmp/mine13/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "CPP-FAIL $n"; cat /tmp/mine13/err; }; }
  [ -f go/$n.go ] && { go vet go/$n.go 2>/tmp/mine13/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "GO-FAIL $n"; cat /tmp/mine13/err; }; }
  [ -f java/$n.java ] && { javac -d /tmp/mine13 java/$n.java 2>/tmp/mine13/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "JAVA-FAIL $n"; cat /tmp/mine13/err; }; }
  if [ -f rust/$n.rs ]; then
    cat rust/common/shim.rs rust/$n.rs > /tmp/mine13/s.rs
    rustc --edition 2021 --crate-type lib /tmp/mine13/s.rs -o /tmp/mine13/out.rlib 2>/tmp/mine13/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "RUST-FAIL $n"; cat /tmp/mine13/err; }
  fi
done
echo "mine13 pass=$pass fail=$fail"
