# 多语言移植规范（给移植工人）

任务：把指定的 Python 题解逐题改写成 C、C++、Go、Rust、Java 五个语言版本，各放到
`solutions/<lang>/<编号>.<ext>`。Python 原题解在 `solutions/python3/<编号>.py`（含中文注释，
读懂它的算法，忠实移植，不要换算法）。

## 目录与文件命名（编号就是 LeetCode 题号，和 py 文件名一致）
- C:    `solutions/c/<n>.c`
- C++:  `solutions/cpp/<n>.cpp`
- Go:   `solutions/go/<n>.go`
- Java: `solutions/java/<n>.java`
- Rust: `solutions/rust/<n>.rs`

## 每语言签名规范（必须和 LeetCode 编辑器里的签名一致，否则不算通过）
- **C**: 函数签名模仿 LeetCode C 模板。返回动态数组的用 `int* f(..., int* returnSize)` 设置 `*returnSize`。
  需要 `#include "common.h"`（已含 stdlib/string/stdbool/stdint/math/limits 与 ListNode/TreeNode 定义）。
  不要在文件里重复定义 ListNode/TreeNode。
- **C++**: `#include "common.h"`（已含常用 STL + `using namespace std;`），写成 `class Solution { public: ... };`
  用 LeetCode 的方法签名（`vector<int>&`、`string`、`TreeNode*` 等）。TreeNode/ListNode 若签名用到，自行在文件内定义（common.h 没放，避免与题面冲突时可自己加最小定义）。
- **Go**: 每文件 `package sol`。函数用小写开头即可（这是移植归档，不要求导出）。签名模仿 LeetCode Go：`func f(nums []int, target int) []int` 等。链表/树节点类型：LeetCode Go 用 `ListNode`/`TreeNode`，如题面需要请在文件内定义最小结构体。
- **Java**: 每文件一个顶层 `class Solution { public ... }`（文件名 `<n>.java` 会让 javac 报错，因为文件名≠类名；所以检查脚本用 `-d` 编译到临时目录，类名固定为 Solution 即可，文件名随便）。链表/树节点（`ListNode`/`TreeNode`）若用到，在同一文件内定义成额外 class。需要 `import java.util.*;`。
- **Rust**: `impl Solution { pub fn xxx(...) -> ... { ... } }`，方法名用 snake_case，模仿 LeetCode Rust 签名。
  `Solution`/`ListNode`/`TreeNode` 由 `rust/common/shim.rs` 在检查时自动注入，**你的 .rs 文件里不要重复定义**它们。
  链表/树用 `Option<Box<...>>`。树/链表的 LeetCode 签名参数常是 `Option<Box<ListNode>>` 等，按题面写。

## 移植原则
1. 读 `python3/<n>.py`，保留它的算法思路和注释语义（中文注释也翻译/改写成目标语言里自然的注释）。
2. 边界与 Python 语义对齐：整除、负数取模（Python 的 `%` 对负数结果非负，C/Rust/Go 不同，需要时手动处理）、空输入、越界。
3. 动态内存：C 里 malloc 出来的返回数组按 LeetCode 约定不必 free（评测如此），但中间临时数组要 free。
4. 不要写 main 函数，不要自测代码，只写题解本体（LeetCode 是单文件编译单元）。

## 编译验证（每个工人必须自己跑，通过才算完成）
```
cd solutions
export PATH="$HOME/.cargo/bin:$PATH"
for l in c cpp go java rust; do ./check.sh $l; done
```
`check.sh` 逐文件做单文件编译检查（C 用 gcc -fsyntax-only，C++ g++，Java javac，Go go vet，Rust rustc shim+lib）。
看到 `[lang] pass=.. fail=0` 才算那门语言这一批全部通过。失败就改到自己编译通过。

## 一个完整例子（题 1 Two Sum，Python: 哈希表一次遍历）
见已完成的 `solutions/{c,cpp,go,java,rust}/1.*`，照这个风格写。

## 交付
处理完你负责的题号列表后，回复一份简报：每题 5 语言是否都编译通过；有任何一题某语言实在无法移植（例如依赖 LeetCode 私有类型且无法自洽定义），列出来并说明原因，不要留下半成品文件（宁缺毋滥，写不出就不放该文件）。
