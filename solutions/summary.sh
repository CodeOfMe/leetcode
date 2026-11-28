#!/bin/bash
# 汇总五语言移植结果：逐目录统计文件数与编译通过情况
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
py=$(ls python3/*.py 2>/dev/null | wc -l | tr -d ' ')
echo "Python 题解: $py 道"
echo "-------------------------------"
for entry in c:c cpp:cpp go:go java:java rust:rs; do
  l="${entry%%:*}"; ext="${entry##*:}"
  count=$(ls "$l"/*."$ext" 2>/dev/null | wc -l | tr -d ' ')
  printf '[%s] 文件数=%s\n' "$l" "$count"
done
echo "-------------------------------"
echo "编译检查:"
for l in c cpp go java rust; do ./check.sh $l; done
