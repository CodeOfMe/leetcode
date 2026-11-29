#!/bin/bash
# per-file compile check for MY assigned files only
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
NS="172 173 174 179 187 188 189 198 199 200 201 202 203 204 205 206 207 208 209 210 211 212 213 214 215 216 217 218 219 220 221 222 223 224 225 226 227 228 229 230"
[ -n "$1" ] && NS="$@"
mkdir -p /tmp/mine5
pass=0; fail=0
for n in $NS; do
  [ -f c/$n.c ] && { gcc -std=c17 -Wall -Wextra -fsyntax-only -I c/common c/$n.c 2>/tmp/mine5/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "C-FAIL $n"; cat /tmp/mine5/err; }; }
  [ -f cpp/$n.cpp ] && { g++ -std=c++17 -Wall -Wextra -fsyntax-only -I cpp/common cpp/$n.cpp 2>/tmp/mine5/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "CPP-FAIL $n"; cat /tmp/mine5/err; }; }
  [ -f go/$n.go ] && { go vet go/$n.go 2>/tmp/mine5/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "GO-FAIL $n"; cat /tmp/mine5/err; }; }
  [ -f java/$n.java ] && { javac -d /tmp/mine5 java/$n.java 2>/tmp/mine5/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "JAVA-FAIL $n"; cat /tmp/mine5/err; }; }
  if [ -f rust/$n.rs ]; then
    cat rust/common/shim.rs rust/$n.rs > /tmp/mine5/s.rs
    rustc --edition 2021 --crate-type lib /tmp/mine5/s.rs -o /tmp/mine5/out.rlib 2>/tmp/mine5/err && pass=$((pass+1)) || { fail=$((fail+1)); echo "RUST-FAIL $n"; cat /tmp/mine5/err; }
  fi
done
echo "mine pass=$pass fail=$fail"
