# 赛场速查

不知道该用哪个模板，先看手册的[题面速查表](../Algorithm-template.md#按题面查找)。

## 环境与排错

上场只抄一份脚本 [run.sh](../run.sh)，要抄的约 34 行，存成 `r` 后 `chmod +x r`。打印版第 3 页有脚本和完整的赛场流程。

| 命令 | 做什么 | 什么时候用 |
|---|---|---|
| `./r a` | 查错编译，跑 `a*.in` 和 `a/*.in`，和同名的 `.ans` 或 `.out` 比对 | 每次改完代码 |
| `./r a f` | 按 `-O2` 编译，跑同样的数据，看用时 | 交题前，用最大的数据 |
| `./r a s` | `gen.cpp` 造数据，和暴力 `slow.cpp` 对拍 1000 组 | 样例过了却 WA |
| `./r pch` | 预先编译头文件，以后每次编译约快一倍 | 可选，机器慢时用 |

为什么不写 Makefile：make 只管编译，逐个比对样例和对拍还是要写脚本，Makefile 又必须用制表符缩进，手抄容易错。

为什么要两套编译选项：

- **查错**用 `-O1 -g -D_GLIBCXX_DEBUG -fsanitize=address,undefined`，能指出越界、溢出、除以 0 和失效迭代器在哪一行。它慢很多，不能用来估时间。
- **测速**用 `-O2`，和评测机接近，但越界时可能照样输出“正确”答案。
- 警告只开 `-Wall -Wextra -Wshadow=local`。`-Wconversion` 误报太多，会淹没有用的警告。

结果里 OK 是通过，WA 是答案不同，EXIT 124 是超过 10 秒，其他 EXIT 是运行出错。提示里第一处 `a.cpp:行号` 就是出错的位置。脚本会把栈调到系统允许的最大值，评测机的栈可能小得多，长链上的遍历最好不用递归。`-DLOCAL` 只在查错编译时打开，`DBG(x)` 里不要写会改变变量的式子。

## 编译优化与空间

通常使用 `-O2`。若比赛允许，先在实际数据上比较 `-O3 -funroll-loops` 的时间与二进制大小。源文件中的 GCC 写法为 `#pragma GCC optimize("O3,unroll-loops")`。只有明确评测 CPU 支持时才开启 `-mavx2` 等目标指令，公共模板不预设指令集。交互题每次发完询问必须刷新，并在收到终止信息时退出。

这里的 `int` 占 8 字节。长度为 500 万的数组约为 38.15 MiB，二维向量还要计入逐行管理开销，持久化结构要按克隆的节点数估算。Linux 可用 `/usr/bin/time -v ./a < a.in` 查看峰值常驻内存。不要相减两个不同对象的地址估算内存。基准见 [性能记录](benchmarks.md)。

## 常用容器与位运算

| 操作 | 说明 |
|---|---|
| `vector dp(n+1,vector<int>(m+1))` | 1 起的二维零表 |
| `vector<vector<int>> g(n+1)` | 1 起邻接表 |
| `bitset<128> b` | 位号为 0 到 127，最低位为 0 |
| `b.set()`、`b.reset()`、`b.flip()` | 全置一、全清、全翻转，也能传入单个位号 |
| `b.test(i)`、`b[i]` | 检查与直接访问，第一个检查越界 |
| `b.count()`、`b.size()`、`b.any()`、`b.none()` | 查询置位数、位宽、是否非空、是否为空 |
| `a & b`、`a \| b`、`a ^ b`、`~a` | 交、并、异或、取反 |
| `a << k`、`a >> k`、`a <<= k`、`a >>= k` | 左右移及原地移位，标准 bitset 的 k 是无符号数 |
| `b._Find_first()`、`b._Find_next(i)` | libstdc++ 扩展，找不到时返回位宽 |
| `popcount(x)`、`countr_zero(x)`、`bit_width(x)` | C++20 的置位数、末尾零数、有效位宽，x 用 u64 |

需要运行期位宽时使用 [DynamicBitset](../algo/misc/dynamic_bitset.hpp)。内建整数移位前应验证移位量，小于 0 或不小于位宽的移位都会引起未定义行为。

## 两组常用恒等式

取 F₀ = 0，F₁ = 1。斐波那契矩阵的第 n 次幂两行分别是 (Fₙ₊₁, Fₙ) 和 (Fₙ, Fₙ₋₁)。由矩阵幂的乘法可得
$F_{n+m}=F_{n+1}F_m+F_n F_{m-1}$，负下标满足 $F_{-n}=(-1)^{n+1}F_n$。

将点 (x,y) 映射到 (x+y,x-y)，新坐标的切比雪夫距离等于原曼哈顿距离。反过来，新坐标的曼哈顿距离是原切比雪夫距离的两倍。整数题宜在最后统一除以 2，以免截断半整数。加减法可能超出 64 位时先转 i128。

## 对拍与合作

`tools/duel.py` 把种子作为生成器的最后一个参数，标准输出作为输入。给出参考程序时比较输出，构造题时调用校验器并传入原始输入、选手输出两个文件路径，以退出码 0 表示通过。任一环节失败都会在 `.build/failures/` 留下种子、输入和已有输出。

```sh
python3 tools/duel.py --generator ./data --candidate ./solve --reference ./slow
make examples
python3 tools/duel.py --generator 'python3 examples/misc_construct/data.py' \
    --candidate .build/normal/examples/misc_construct \
    --checker 'python3 examples/misc_construct/checker.py' --seed 7 --rounds 20
```

提交前核对题目范围、多测清空、数组占位、闭开区间、相等时的选择、无解输出和浮点精度。先做手算样例，再对拍小数据，最后跑最大规模与退化形状。队友等待评测时可以准备边界数据或核对证明。原附图保留在 [vuqa.png](../vuqa.png)。
