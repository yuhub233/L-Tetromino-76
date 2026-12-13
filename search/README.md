# Reproducing the searches · 复算指南

[English note](../notes/RESULT.md) · [中文研究笔记](../notes/RESULT.zh-CN.md) · [Project](../README.md)

**Most readers need only `python verify.py` and `python audit.py` from the repository root.** The C programs below perform substantial computation. They are optional, do not use the GPU, and are not run by the verification workflow. Keep fresh output separate from the archived logs.

**一般读者只需在仓库根目录执行上面两条 Python 命令。** 以下是从头穷举的可选步骤，可能长时间占用 CPU。自动核验不会启动穷举。请把新结果另存，切勿覆盖原始记录。

## 1. Meet in the middle · 上下拼接

From the repository root, in a POSIX shell with a C99 compiler / 在有 C99 编译器的 POSIX 终端中，从仓库根目录运行：

```sh
cd search
cc -std=c99 -O3 enumerate.c -o enumerate
./enumerate > recomputed.txt && diff -u enumeration.txt recomputed.txt
```

A successful comparison prints no differences. The final summary should be `Boards: 160; balanced tilings: 4`. A nonzero exit or an `INCOMPLETE` message is a failure, not evidence of zero solutions. The saved run called the same `enumerate` function on Windows via `AS_DLL`; `get_solution` returned the grids, relabelled in order of first appearance. The ordinary executable prints statistics, not the grids.

比较无差异时 `diff` 没有输出。末行应为 `Boards: 160; balanced tilings: 4`。异常退出或 `INCOMPLETE` 表示未完成，不能当成零解。原计算在 Windows 通过 `AS_DLL` 调用同一枚举函数，用 `get_solution` 取回解图，按首次出现顺序重编号。普通命令行版输出统计表，不另外输出解图。

| [Log](enumeration.txt) field | Meaning · 含义 |
|---|---|
| `width height` | Shorter and longer side · 短边与长边 |
| `stored` | Lower prefixes retained · 保留的下半部方案数 |
| `joins` | Compatible complete boards before recounting · 拼接后待重新计数的整板数 |
| `legal` | Every degree is 4 or 6, balance not yet required · 只要求邻居数属于 4、6 |
| `max_sixes` | Largest degree-six population among legal boards, or 0 if none · 最多的 6 邻砖数，无解记 0 |
| `balanced` | Equal populations of both degrees · 两类等多的铺法数 |

## 2. Direct search · 逐行铺设

Start again from the **repository root**. The second implementation targets **64-bit Windows**, x86-64 with BMI2, Clang, `lld-link` and 64-bit Python. The first driver argument is a timeout in seconds **per rectangle**; the rest are widths. Use `2` alone instead of `(2..16)` for a small test.

重新从**仓库根目录**开始。第二套程序需要支持 BMI2 指令的 x86-64 Windows 电脑、Clang、`lld-link` 和 64 位 Python。下面的 PowerShell 命令逐个宽度运行，3600 是每种尺寸的超时秒数。如只想做小测试，可将 `(2..16)` 换成 `2`。

```powershell
cd search\second-check
.\build.ps1
python driver.py 3600 (2..16) | Tee-Object -FilePath recomputed.txt
```

The archived files [run0](second-check/run0.txt), [run1](second-check/run1.txt) and [run2](second-check/run2.txt) are **parts of one sweep**, not three repetitions. Compare the 166 `DONE` records by width and height. The columns are `time width height DONE nodes balanced full seconds`. The `full` field counts leaves after balance pruning and is **not** the first program's `legal` column. Only `balanced` should be compared across algorithms. Expect four at 16 × 19, zero elsewhere. Timings and progress lines vary. An `INCOMPLETE` record requires a rerun with a larger timeout.

三份日志合在一起才是一遍搜索。按宽和高对照 166 条 `DONE` 记录，其中第六列是平衡解数量，只有 16 × 19 为 4，其他均为 0。第七列 `full` 已经过平衡条件的剪枝，不能与第一套的 `legal` 比较。耗时和进度行会变化。遇到 `INCOMPLETE` 请增大超时重新计算对应尺寸。

The six extra boards below area 32 are excluded by parity and the degree-six requirement. At width 17 and height at least 17, the only area through 304 is 289, not divisible by 8.

面积小于 32 的六种额外尺寸由奇偶性和 6 邻要求即可排除。短边为 17 且总面积不超过 304 时，只可能是 17 × 17，面积 289 不是 8 的倍数。
