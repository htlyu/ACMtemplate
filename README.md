# ACM / ICPC 竞赛算法模板

**[离线索引](ACMtemplate.html) · [新手指南](docs/beginner.md) · [查阅手册](Algorithm-template.md) · [A4 打印版](Algorithm-template.pdf) · [80 道完整例题](examples/README.md) · [赛场速查](docs/contest.md)**

SCUTSKY · South China University of Technology

仓库按 10 类收录 284 种算法，其中 35 种另有优化版，共 319 份可单独导出的 GNU++20 模板。每份程序只需写一次[公共环境](Algorithm-template.md#公共环境)。从 [template.cpp](template.cpp) 开始时，把 [algo](algo/) 中所需的算法粘贴到 `solve()` 前即可。手册每项末尾附最小调用，[examples](examples/) 中的整题都能直接提交。

本地打开 [ACMtemplate.html](ACMtemplate.html)，搜索题型或名称，直接复制含头文件的独立代码，或下载带最小调用的单文件。多个算法同用时，先用下方的组合命令去重。

不知道用哪个模板时，先查手册的[题面速查表](Algorithm-template.md#按题面查找)，打印版在第 2 页。上场怎么编译、测样例、查越界和对拍，见打印版第 3 页的赛场流程，脚本是 [run.sh](run.sh)。

有些模板有两份。正常版是课本写法，好懂好改，平时抄它。优化版的文件名多一个 `_fast`，更快或更省内存。同名实现只能选一份。切换版本时还需核对节点编号、公开字段和整数范围。组合导出遇到同名依赖会提示可用的替代命令。例如 `make paste NAME=string/trie_fast`。手册里优化版紧跟在正常版后面，两份合用一个编号，目录只列一行。

Bellman-Ford、单次第 k 小、逆序对、集合划分、虚树最小割、树上路径颜色种数、矩阵快速幂和 Z 函数统一使用普通版。序列 Splay、非负差分约束、莫队排序、最大异或路径、树哈希、线段树优化建图、时间分治也只保留不带 `_fast` 的入口。

从旧版迁移时，前缀函数、KMP、CRT、扩展欧几里得、Borůvka、最小环、行列式、区间分块、线性筛、下凸壳、Dijkstra、分层最短路、区间异或线性基、动态树、区间背包和序列 Treap 改用同名普通版。约数枚举、可撤销并查集、实数峰值、重链剖分和异或线性基也统一使用不带 `_fast` 的名称。常用调用保持一致。直接访问内部状态或使用优化版专有接口时注意以下变化。

- 序列 Splay 改成自顶向下的 `splay(x,k)`，不再保存父指针或提供 `rotate/kth/range`。翻转、取值和导出调用不变。
- `mo_order` 的左右端均须在 0 到 n 之间。普通模式同桶内顺序不限，回滚模式块内右端不降，额外空间 O(n+m)。
- 树哈希用 `t.up(u)` 代替 `t.up[u]`，按需计算父侧哈希。遍历顺序 `order` 现在是 BFS 序，不能当作子树连续的 DFS 序。
- 区间建图保留原点 1 到 n。辅助点改用 `up(i)`、`down(i)` 取号，叶子从 n 开始。用 `segment_nodes(n,l,r,visit)` 枚举区间节点，原来的 `nodes`、`split` 和 `build` 不再提供。
- 时间分治在边表副本中交换事件，回调仍按时刻递增。自定义状态的答案不能依赖同一时刻的事件加入顺序。
- 动态树普通版用 `split(x,y)` 判断连通，成功时路径所在的辅助树根为 y。旧代码若用 `expose(x,y)` 取得根编号，改写为 `split(x,y) ? y : 0`。
- `Hld` 的轻子树编号顺序可能变化，按当前的 `in` 和 `rev` 重新映射。可直接组合 `tree/virtual_tree` 和 `tree/subtree_modes_fast`。
- `RollbackDsu` 用 `p` 存父节点或负大小，撤销栈为 `st`。优先调用 `find`、`size` 和 `snapshot`。
- `XorBasis` 按主元升序紧密存储，遍历有效行用 `row[0..rank)`。实数峰值改用黄金分割，最优平台上的返回点可能不同。

打印版目录点击整行可跳转。组合模板先给必要依赖，短竖线标出本体开头。已经抄过依赖时，点英文名就能直达本体。每页顶部列出本页的编号范围。为了省纸，短注释印在代码行右边，独占一行的大括号压矮，代码本身和源文件一样。

只求后缀顺序时可直接用 `make paste NAME=string/suffix_array`。还要逆排名、相邻 LCP 或不同子串数时取 `string/suffix_info`，在线比较子串用 `string/suffix_lcp`。其余常见拆法见[接口与选用说明](docs/experiments/interfaces.md)。

## 新手从这里开始

1. 读[新手指南](docs/beginner.md)，十分钟弄清怎么看条目、怎么用模板，术语也能在里面查。
2. 在手册的[题面速查表](Algorithm-template.md#按题面查找)里找到和题目像的一句，点进去先抄正常版。每个条目都写了它解决什么题、怎么调用、容易错在哪里、为什么能算对。
3. 用 `make demo` 导出能直接运行的小程序，改改数据看输出。

## 从一道最大流开始

```sh
make demo NAME=graph/dinic > /tmp/dinic.cpp
g++ -std=gnu++20 -O2 /tmp/dinic.cpp -o /tmp/dinic
/tmp/dinic
```

程序输出 `3`。示例在 1 → 2 → 3 上依次加入容量为 4 和 3 的边，调用 `f.max_flow(1, 3)` 取得本次增广量。求出最大流后，可用 `f.min_cut(1)` 读取最小割的源侧。

| 想做什么 | 命令 |
|---|---|
| 复制到空文件，只需再写一个 `signed main()` | `make single NAME=graph/dinic` |
| 只复制算法，粘贴进已有比赛模板 | `make paste NAME=graph/dinic` |
| 导出含公共环境、空 `solve()` 和主函数的文件 | `make paste NAME=graph/dinic FULL=1 > /tmp/a.cpp` |
| 合用多个算法，自动展开依赖并去重 | `make paste NAME="tree/hld tree/lca_rmq"` |
| 导出带公共环境和最小调用的可运行程序 | `make demo NAME=string/kmp` |
| 导出完整例题 | `make submit FILE=examples/offline_kth.cpp` |
| 查错编译并跑全部样例 | `./run.sh examples/offline_kth` |

[比赛起始文件](template.cpp) 默认单测。需要多测时打开 `cin >> T;`，在 `solve()` 里构造本轮的数据结构。普通整数统一用 `#define int long long`，主函数用 `signed main()`，额外的系统头放在宏之前。按需要选择 `u64`、`i128` 和 `u128`，在可能溢出的运算之前提升类型。

数组、图和树从 1 开始，通常用闭区间 `[l,r]`，数组第 0 项留空。字符串从 0 开始，用半开区间 `[l,r)`。边表、询问列表和按输入顺序排列的答案通常没有占位项。特殊编号、返回值和会改动原状态的操作见对应条目。

## 分类索引

| 手册 | 算法 | 优化版 | 源码 | 常用内容 |
|---|---:|---:|---|---|
| [数据结构](Algorithm-template.md#data_structure) | 71 | 17 | [data_structure](algo/data_structure/) | RMQ、树状数组、线段树、可持久化结构、平衡树、动态树、莫队、数点 |
| [树](Algorithm-template.md#tree) | 17 | 3 | [tree](algo/tree/) | 重链剖分、LCA、直径、最小生成树、点分治、虚树、树上差分 |
| [图论](Algorithm-template.md#graph) | 58 | 4 | [graph](algo/graph/) | 最短路、连通性、2-SAT、支配树、匹配、网络流、上下界 |
| [字符串](Algorithm-template.md#string) | 31 | 7 | [string](algo/string/) | KMP、Trie、AC 自动机、后缀数组、SAM、回文树、Lyndon |
| [动态规划](Algorithm-template.md#dp) | 20 | 4 | [dp](algo/dp/) | 背包、数位、区间、状压、换根、斜率优化、决策单调性 |
| [数论](Algorithm-template.md#math) | 17 | 0 | [math](algo/math/) | 筛法、莫比乌斯、杜教筛、组合数、CRT、BSGS、原根、分解质因数 |
| [多项式](Algorithm-template.md#poly) | 20 | 0 | [poly](algo/poly/) | NTT、FFT、求逆、ln、exp、开根、多点求值、插值、线性递推 |
| [线性代数](Algorithm-template.md#linear_algebra) | 13 | 0 | [linear_algebra](algo/linear_algebra/) | 矩阵、消元、行列式、矩阵树定理、线性基、单纯形 |
| [计算几何](Algorithm-template.md#geometry) | 14 | 0 | [geometry](algo/geometry/) | 凸包、半平面交、圆、最近点对、三角剖分、三维几何 |
| [杂项](Algorithm-template.md#misc) | 23 | 0 | [misc](algo/misc/) | 第 k 小、三分、高精度、博弈、模拟退火、快读快写、调试 |

原手册的 229 个代码块逐项对应到[迁移与验证清单](docs/migration.md)，可按旧章节或行号查找合并后的实现、整题及工具。手册的每个条目都链接到相关测试。

## 验证范围

- `make test` 在空白文件中依次写入公共环境、单份算法和最小主函数。原始头文件和手册片段分别编译运行，另测比赛模板、全库正序包含与逆序导出。[示例校验表](tests/sample_checks.tsv)逐字核对 316 份示例的输出，另外 3 份（计时器、随机数据、调试宏）检查结果条件。例题直接编译单文件版本。
- [182 个 C++ 测试程序](tests/)含 468 个随机组，优化版与正常版互相对拍。覆盖多测清空、重复值、深链、重边、自环、极限整数、精度和反例重放。Python 测试另查导出、同步、样例校验和测量工具。
- 80 道整题配有 198 组输入输出，12 道使用独立校验器检查构造。还可按题型运行[独立整题对拍](tests/problems/)，[44 组实测记录](bench/compare/programs.json)合计 83,000 次进程调用。
- `make print-check` 直接从 PDF 读回公共环境和 319 份代码，分别编译运行，再按依赖组合核对示例。
- [GitHub Actions](.github/workflows/check.yml) 分开检查竞赛代码、运行安全和文档。完整重放命令与测试范围见[编译指南](COMPILE_GUIDE.md)。

## 性能与适用范围

[常用基准](docs/benchmarks.md)记录本版在 Apple M3、macOS、GCC 16.2 下的实测。`make bench` 运行 [39 项负载](tools/bench.py)，包括构造输入、预处理和实际操作。

最早的 179 份模板另有[历史选型记录](docs/research.tsv)与[实验方法](docs/experiments/method.md)。部分入口已经改名或移除，历史计时不代表当前性能。存档缺失的部分见[编译指南](COMPILE_GUIDE.md#复核逐项优化)。

默认整数每个占 8 字节，500 万个元素约占 38.15 MiB。估算总内存时还要算上原输入、工作区、容量增长和答案。若调用端不再需要传入的数组，可对按值接收的参数传 `move(a)`。先在条目中核对下标、值域、修改和查询顺序。

使用前核对题目要求。哈希存在碰撞可能，实数消元需要按数据量级选择容差，随机平衡树给出期望复杂度。两表各半匹配使用精确枚举和增量增广，最坏时间仍是指数级，只适合小规模。

## 构建与维护

日常测试需要 GNU Make、Python 3.10 以上和支持 GNU++20 的 GCC。打印版使用 XeLaTeX 与 Linux 字体。完整依赖和单组重放方法见[编译指南](COMPILE_GUIDE.md)。

| 命令 | 工作范围 |
|---|---|
| `make test JOBS=3` | 独立编译、组合、回归、小规模对拍和整题 |
| `make stress` | 默认每个随机组 1,000 轮，失败时保存种子和现场 |
| `make sanitize SAN_JOBS=2` | 使用 ASan 和 UBSan 跑回归、随机组和整题 |
| `make problems GROUPS=splay` | 对照朴素解运行对应的整题程序 |
| `make verify GROUPS=budget-released` | 用常规模式和双消毒重放独立验证程序 |
| `make compare IDS=123` | 对照基线与当前的后缀数组，预热后轮换顺序 |
| `make trace IDS=123` | 在计时外逐字核对同一负载的实际输出 |
| `make research-check` | 核验历史实验快照，当前仓库缺少部分存档 |
| `make bench` | 复测性能与内存，输出到 `.build/bench/results.md` |
| `make offline` | 由当前源码及说明生成离线索引，用 `python3 tools/offline.py --check` 核对 |
| `make sync` | 用同名原件更新组合模板与整题中的内嵌实现 |
| `make format` | 用 clang-format 格式化并同步 |
| `make docs` | 生成离线索引、手册、迁移表和整题目录，检查 A4 排版 |
| `make docs-check` | 无需 TeX，核对当前源码、生成文档与 PDF 指纹 |
| `make check` | 按顺序执行格式和文档核对、全量测试、对拍、安全检查、基准与排版 |

本模板仅供学习和竞赛使用。
