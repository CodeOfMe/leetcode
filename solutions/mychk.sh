#!/bin/bash
# Targeted compile check for assigned problems. Usage: bash mychk.sh <n> [<n> ...]
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
mkdir -p /tmp/lc
chk() {
  n=$1
  gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common c/$n.c 2>/tmp/lc/e && echo "c/$n OK" || { echo "c/$n FAIL"; cat /tmp/lc/e; }
  g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common cpp/$n.cpp 2>/tmp/lc/e && echo "cpp/$n OK" || { echo "cpp/$n FAIL"; cat /tmp/lc/e; }
  go vet go/$n.go 2>/tmp/lc/e && echo "go/$n OK" || { echo "go/$n FAIL"; cat /tmp/lc/e; }
  javac -d /tmp/lc java/$n.java 2>/tmp/lc/e && echo "java/$n OK" || { echo "java/$n FAIL"; cat /tmp/lc/e; }
  if grep -q 'struct Solution' rust/$n.rs; then grep -v 'pub struct Solution;' rust/common/shim.rs > /tmp/lc/shim.rs; else cat rust/common/shim.rs > /tmp/lc/shim.rs; fi
  cat /tmp/lc/shim.rs rust/$n.rs > /tmp/lc/shimmed.rs
  rustc --edition 2021 --crate-type lib /tmp/lc/shimmed.rs -o /tmp/lc/out.rlib 2>/tmp/lc/e && echo "rust/$n OK" || { echo "rust/$n FAIL"; cat /tmp/lc/e; }
}
for n in "$@"; do chk $n; done
