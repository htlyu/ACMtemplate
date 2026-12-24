# ACM / ICPC 竞赛算法手册

**GNU++20** · 211 份算法模板 · [A4 打印版](Algorithm-template.pdf) · [整题索引](examples/README.md) · [迁移与验证记录](docs/migration.md) · [性能记录](docs/benchmarks.md) · [赛场速查](docs/contest.md)

## 公共环境

每份程序只在开头写一次下面的代码。算法条目保留所需实现和最小 `signed main()`。已有[比赛模板](template.cpp)时，在 `solve()` 前粘贴算法，按需把示例调用放进 `solve()`。

```cpp
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;
```

`make paste NAME=graph/dinic` 只导出算法。合用多个算法时，`make paste NAME="tree/hld tree/lca_rmq"` 自动去重。`make demo NAME=graph/dinic` 可直接导出带公共环境和最小主函数的完整程序。

数组、树、图从 1 起，普通区间为闭区间 `[l,r]`。字符串从 0 起，取 `[l,r)`。按输入顺序存放的边表、查询列表和结果列表一般没有占位项。`int` 统一扩展为有符号 64 位。注意移位、乘法和累加的中间结果。

每项的测试链接列出引用该实现的测试程序。各算法所用的独立参考、边界和限制见迁移记录及测试源码。示例程序均为可以直接提交的单文件版本。

## 分类索引

### 数据结构 · 69

[01.01 一维稀疏表](#a1)　[01.02 二维稀疏表](#a2)　[01.03 位掩码分块 RMQ](#a3)　[01.04 右侧首个更大元素](#a4)　[01.05 一维滑窗最值](#a5)　[01.06 二维滑窗最值](#a6)　[01.07 可删大根堆](#a7)　[01.08 并查集](#a8)　[01.09 模差并查集](#a9)　[01.10 队列带权并查集](#a10)　[01.11 稀疏异或带权并查集](#a11)　[01.12 离散化](#a12)　[01.13 拉链哈希表](#a13)　[01.14 树状数组与前缀二分](#a14)　[01.15 区间加树状数组](#a15)　[01.16 二维树状数组](#a16)　[01.17 二维区间加树状数组](#a17)　[01.18 有符号整数稳定基数排序](#a18)　[01.19 离线二维差分与求和](#a19)　[01.20 子区间最小值之和](#a20)　[01.21 无标记区间加与树上二分](#a21)　[01.22 翻转点压缩树](#a22)　[01.23 可持久化区间加法](#a23)　[01.24 波列矩阵与前 k 大之和](#a24)　[01.25 批量持久化区间 mex](#a25)　[01.26 权值线段树合并与分裂](#a26)　[01.27 可撤销并查集](#a27)　[01.28 时间分治与离线连通性](#a28)　[01.29 树上按颜色统计路径](#a29)　[01.30 扫描线求矩形并面积](#a30)　[01.31 含唯一值的子数组计数](#a31)　[01.32 精确线段李超树](#a32)　[01.33 动态开点李超树](#a33)　[01.34 前缀最大点积](#a34)　[01.35 单侧递归与可见斜率](#a35)　[01.36 吉司机线段树与历史峰值](#a36)　[01.37 三属性卡牌计数](#a37)　[01.38 区间赋值与历史最大值](#a38)　[01.39 区间采样与历史和](#a39)　[01.40 最短覆盖后缀左端点之和](#a40)　[01.41 Splay 区间翻转](#a41)　[01.42 按值分裂的 FHQ Treap](#a42)　[01.43 按顺序批量扣费](#a43)　[01.44 隐式 FHQ Treap 与位置加权和](#a44)　[01.45 动态森林 Link-Cut Tree](#a45)　[01.46 仅连根与断父边的动态 LCA](#a46)　[01.47 动态正向跳跃](#a47)　[01.48 保留最新边的生成森林](#a48)　[01.49 边区间连通块数](#a49)　[01.50 最小极差生成树](#a50)　[01.51 分块区间加与计数](#a51)　[01.52 在线区间众数](#a52)　[01.53 莫队的两遍分桶](#a53)　[01.54 普通莫队](#a54)　[01.55 众数出现次数](#a55)　[01.56 带修改莫队](#a56)　[01.57 带修改区间数颜色](#a57)　[01.58 回滚莫队](#a58)　[01.59 区间等值最远距离](#a59)　[01.60 区间最大频次乘积](#a60)　[01.61 树上莫队](#a61)　[01.62 树上路径数颜色](#a62)　[01.63 闭区间端点与点的联合扫描](#a63)　[01.64 二维偏序与矩形点权和](#a64)　[01.65 三维偏序与长方体点权和](#a65)　[01.66 四维偏序优化 DP](#a66)　[01.67 高维严格偏序](#a67)　[01.68 赋值与区间第 k 小的整体二分](#a68)　[01.69 猫树分治与区间背包](#a69)

### 树 · 12

[02.01 重链剖分与祖先查询](#a70)　[02.02 Schieber–Vishkin 常数时间 LCA](#a71)　[02.03 稠密图 Prim](#a72)　[02.04 Kruskal 重构森林](#a73)　[02.05 Borůvka 最小生成树](#a74)　[02.06 点分治统计距离点对](#a75)　[02.07 树上启发式合并](#a76)　[02.08 虚树](#a77)　[02.09 虚树最小割](#a78)　[02.10 虚树多源染色](#a79)　[02.11 大根笛卡尔树](#a80)　[02.12 树哈希与换根](#a81)

### 图论 · 50

[03.01 拓扑排序与字典序](#a82)　[03.02 带权邻接表](#a83)　[03.03 边表转带权图](#a84)　[03.04 邻接矩阵 Dijkstra](#a85)　[03.05 堆优化单源距离](#a86)　[03.06 单调降键基数堆](#a87)　[03.07 最轻最短路径树](#a88)　[03.08 单边改权与替换路径](#a89)　[03.09 含负边的距离检查](#a90)　[03.10 Bellman-Ford 扫边法](#a91)　[03.11 SPFA 队列松弛](#a92)　[03.12 最小加法的一行松弛](#a93)　[03.13 有向图 Floyd](#a94)　[03.14 无向最小环与全源距离](#a95)　[03.15 最小加法矩阵乘法](#a96)　[03.16 边权取反次数倍增](#a97)　[03.17 至多 k 条免费边](#a98)　[03.18 同余最短路与余数环](#a99)　[03.19 迭代 Tarjan 分量编号](#a100)　[03.20 强连通分量与缩点](#a101)　[03.21 非负差分约束](#a102)　[03.22 区间下界与最少置一](#a103)　[03.23 桥、割点与双连通分量](#a104)　[03.24 圆方树动态路径查询](#a105)　[03.25 仙人掌最短距离](#a106)　[03.26 2-SAT 与组内互斥](#a107)　[03.27 欧拉路径与回路](#a108)　[03.28 无向三元环计数](#a109)　[03.29 线段树优化建图](#a110)　[03.30 区间蕴含与 2-SAT](#a111)　[03.31 分块稀疏表优化建图](#a112)　[03.32 二分图染色](#a113)　[03.33 二分图最大匹配](#a114)　[03.34 Dinic 最大流与最小割](#a115)　[03.35 最小点覆盖与二分图博弈](#a116)　[03.36 上下界可行流与最大最小流](#a117)　[03.37 最小费用点割](#a118)　[03.38 最小割的强制两侧](#a119)　[03.39 最小割边分类](#a120)　[03.40 整数最小费用流](#a121)　[03.41 实数费用扩展](#a122)　[03.42 上下界最小费用流](#a123)　[03.43 KM 最大权完美匹配](#a124)　[03.44 两表各半的最大权匹配](#a125)　[03.45 点收益与有向割罚分](#a126)　[03.46 最大权闭合子图](#a127)　[03.47 最大密度子图](#a128)　[03.48 DAG 最小路径覆盖](#a129)　[03.49 DAG 最大反链与可选点](#a130)　[03.50 动态删边与退流](#a131)

### 字符串 · 30

[04.01 双模字符串哈希](#a132)　[04.02 大模数单哈希](#a133)　[04.03 前缀函数](#a134)　[04.04 KMP 匹配](#a135)　[04.05 可撤销 KMP 自动机](#a136)　[04.06 Z 函数与扩展匹配](#a137)　[04.07 字典树](#a138)　[04.08 动态 01 Trie 与最小化最大异或值](#a139)　[04.09 可合并的低位压缩 Trie](#a140)　[04.10 树上邻域加一与异或和](#a141)　[04.11 子树距离加权异或和](#a142)　[04.12 可持久化 01 Trie](#a143)　[04.13 AC 多模式匹配](#a144)　[04.14 二进制分组动态 AC 自动机](#a145)　[04.15 倍增后缀数组](#a146)　[04.16 Kasai 与逆排名](#a147)　[04.17 后缀序、排名与不同子串](#a148)　[04.18 后缀 LCP 与子串比较](#a149)　[04.19 SA-IS 诱导排序](#a150)　[04.20 最小循环表示](#a151)　[04.21 后缀自动机与稀疏转移](#a152)　[04.22 离线广义后缀自动机](#a153)　[04.23 SAM 结束位置与文档区间索引](#a154)　[04.24 Manacher 回文半径](#a155)　[04.25 回文自动机与撤销](#a156)　[04.26 最长双倍回文串](#a157)　[04.27 动态回文匹配总分](#a158)　[04.28 位集优化动态匹配](#a159)　[04.29 在线 Border 起点权和](#a160)　[04.30 回文等差分组与划分 DP](#a161)

### 动态规划 · 16

[05.01 背包松弛与不可达状态](#a162)　[05.02 01 与完全背包](#a163)　[05.03 常数空间多重背包](#a164)　[05.04 分组背包](#a165)　[05.05 有依赖的树上背包](#a166)　[05.06 换根求加权距离和](#a167)　[05.07 枚举子掩码](#a168)　[05.08 最小费用集合划分](#a169)　[05.09 双面受热与最少翻面](#a170)　[05.10 双六棋逆向贪心](#a171)　[05.11 基环森林与独立集](#a172)　[05.12 斜率优化](#a173)　[05.13 动态树上最大权独立集](#a174)　[05.14 决策分治与前 k 大和](#a175)　[05.15 决策单调性与在线矩阵搜索](#a176)　[05.16 等值对分段与均值选价](#a177)

### 数论 · 7

[06.01 由质因子枚举约数](#a178)　[06.02 线性筛与约数](#a179)　[06.03 竞赛整数判素与分解](#a180)　[06.04 线性预处理逆元](#a181)　[06.05 扩展欧几里得](#a182)　[06.06 二元一次方程的正解](#a183)　[06.07 中国剩余定理与扩展形式](#a184)

### 线性代数 · 9

[07.01 矩阵乘法与快速幂](#a185)　[07.02 线性方程组的解](#a186)　[07.03 实数高斯消元](#a187)　[07.04 异或方程组消元](#a188)　[07.05 任意模数的行列式](#a189)　[07.06 64 位异或线性基](#a190)　[07.07 图上最大异或和](#a191)　[07.08 区间线性基](#a192)　[07.09 多字异或线性基](#a193)

### 杂项 · 18

[08.01 区间第 k 小](#a194)　[08.02 均值分治与逆序对](#a195)　[08.03 恰选 k 项的分数规划](#a196)　[08.04 根式费用的最小比值路线](#a197)　[08.05 黄金分割求实数峰值](#a198)　[08.06 斐波那契搜索求整数谷底](#a199)　[08.07 折半归并与子集计数](#a200)　[08.08 闭区间合并](#a201)　[08.09 有符号 128 位输出](#a202)　[08.10 缓冲整数读写](#a203)　[08.11 交互式读写](#a204)　[08.12 单调时钟计时](#a205)　[08.13 本地调试宏](#a206)　[08.14 可复现随机数据](#a207)　[08.15 GNU 整数哈希表](#a208)　[08.16 GNU 有序多重集](#a209)　[08.17 定长位集与传递闭包](#a210)　[08.18 动态位集](#a211)

<a id="data_structure"></a>

## 数据结构

<a id="a1"></a>

### 01.01　一维稀疏表

[`data_structure/sparse_table.hpp`](algo/data_structure/sparse_table.hpp) · 34 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　静态区间最值及其最右位置。
- **复杂度**　建表时间与空间 O(n log(n+1))，查询 O(1)。
- **限制**　数组从 1 开始，n ≤ UINT32_MAX，询问非空，默认求最大值。
- **接口**　SparseTable(a,minimum)，query(l,r)，arg_query(l,r)。
- **思路**　只存 32 位下标。取不超过长度的最大 4 的幂作为段长，两端各取两段，起点限制在合法范围，等值取靠右者。
- **推导**　设段长为 d，询问长度在 [d,4d) 中。左右各两段即可覆盖。两侧之间允许次序交错，若全局最右最优点出现在交叠部分，右侧也一定选到它。合并左右的顺序不可交换。
- **测试**　[data_structure_rmq](tests/data_structure_rmq.cpp) · [data_structure_static](tests/data_structure_static.cpp)

```cpp
struct SparseTable {
    vector<int> a;
    vector<vector<uint32_t>> st;
    bool minimum;

    SparseTable(vector<int> v = {}, bool low = false) : a(move(v)), minimum(low) {
        int n = ssize(a) - 1;
        if (n > UINT32_MAX) throw length_error("SparseTable");
        st.emplace_back(a.size());
        iota(st[0].begin(), st[0].end(), 0U);
        for (int d = 1, k = 1; 4 * d <= n; d *= 4, ++k) {
            auto& t = st.emplace_back(n - 4 * d + 2);
            auto& p = st[k - 1];
            for (int i = 1; i < ssize(t); ++i)
                t[i] = better(better(p[i], p[i + d]), better(p[i + 2 * d], p[i + 3 * d]));
        }
    }

    int better(int i, int j) const {
        return (minimum ? a[i] < a[j] : a[i] > a[j]) ? i : j;
    }
    int arg_query(int l, int r) const {
        int k = (bit_width((u64)(r - l + 1)) - 1) / 2, d = 1LL << (k * 2);
        auto& t = st[k];
        r -= d - 1;
        return better(better(t[l], t[min(l + d, r)]), better(t[max(l, r - d)], t[r]));
    }
    int query(int l, int r) const { return a[arg_query(l, r)]; }
};

signed main() {
    SparseTable st({0, 3, 3, 1});
    cout << st.arg_query(1, 3);
}
```

<a id="a2"></a>

### 01.02　二维稀疏表

[`data_structure/sparse_table_2d.hpp`](algo/data_structure/sparse_table_2d.hpp) · 48 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　静态子矩形最大值。
- **复杂度**　建表时间与空间 O(nm log(n+1) log(m+1))，查询 O(1)。
- **限制**　行列从 1 开始，矩形非空，nm ≤ INT32_MAX。每个有效起点存 8 字节。
- **接口**　SparseTable2D(a)，query(x1,y1,x2,y2)。
- **思路**　高和宽各按 4 倍增长。每个方向先取两端，长度超过两倍段长才向内补两段。只取四角会漏掉 1×3 中间的最大值。
- **测试**　[data_structure_rmq](tests/data_structure_rmq.cpp) · [data_structure_static](tests/data_structure_static.cpp)

```cpp
struct SparseTable2D {
    int m = 0;
    vector<vector<vector<int>>> st;

    SparseTable2D(const vector<vector<int>>& a) {
        int n = ssize(a) - 1;
        if (n < 1 || a[1].size() < 2) return;
        m = ssize(a[1]) - 1;
        if (n > INT32_MAX / m) throw length_error("SparseTable2D");
        for (int h = 1, i = 0; h <= n; h *= 4, ++i) {
            auto& row = st.emplace_back();
            for (int w = 1, j = 0; w <= m; w *= 4, ++j) {
                int r = n - h + 1, c = m - w + 1;
                auto& t = row.emplace_back(r * c);
                if (!i && !j) {
                    for (int x = 0; x < n; ++x)
                        copy_n(a[x + 1].begin() + 1, m, t.begin() + x * m);
                    continue;
                }
                auto& p = j ? row[j - 1] : st[i - 1][0];
                int d = j ? w / 4 : m * h / 4, stride = j ? m - w / 4 + 1 : m;
                for (int x = 0; x < r; ++x)
                    for (int y = 0; y < c; ++y) {
                        int k = x * stride + y;
                        t[x * c + y] = max({p[k], p[k + d], p[k + 2 * d], p[k + 3 * d]});
                    }
            }
        }
    }

    int query(int x1, int y1, int x2, int y2) const {
        int i = (bit_width((u64)(x2 - x1 + 1)) - 1) / 2, h = 1LL << (2 * i);
        int j = (bit_width((u64)(y2 - y1 + 1)) - 1) / 2, w = 1LL << (2 * j);
        int a = x1 - 1, b = x2 - h, l = y1 - 1, r = y2 - w;
        auto row = [&](int x) {
            auto p = st[i][j].data() + x * (m - w + 1);
            int ans = max(p[l], p[r]);
            return r - l <= w ? ans : max({ans, p[l + w], p[r - w]});
        };
        int ans = max(row(a), row(b));
        return b - a <= h ? ans : max({ans, row(a + h), row(b - h)});
    }
};

signed main() {
    SparseTable2D st({{}, {0, 2, 5}, {0, 4, 1}});
    cout << st.query(1, 1, 2, 2);
}
```

<a id="a3"></a>

### 01.03　位掩码分块 RMQ

[`data_structure/block_rmq.hpp`](algo/data_structure/block_rmq.hpp) · 36 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　低空间静态区间最小值。
- **复杂度**　令 b 为完整块数，建表时间与空间 O(n+b log(b+1))，查询 O(1)。
- **限制**　块长 32，数组从 1 开始，询问非空。
- **接口**　BlockRmq(a)，query(l,r)。
- **思路**　掩码低位代表新位置，左移即淘汰过期项。取区间内最高位得到最早的栈元素。两端各取 32 个，中间查整块最小值。
- **推导**　掩码跨块滚动。每个新元素弹出不小于自己的栈顶，剩下的位置越早值越小。查询时把左端点平移至最高位，较早的位自动溢出，右端点保证掩码非零。
- **测试**　[data_structure_rmq](tests/data_structure_rmq.cpp) · [data_structure_static](tests/data_structure_static.cpp)

```cpp
struct BlockRmq {
    vector<int> a;
    vector<uint32_t> mask;
    vector<vector<int>> st;

    BlockRmq(vector<int> v) : a(move(v)), mask(a.size()), st(1) {
        uint32_t s = 0;
        for (int i = 1; i < ssize(a); ++i) {
            s <<= 1;
            while (s && a[i - countr_zero(s)] >= a[i]) s &= s - 1;
            mask[i] = s |= 1;
            if (i % 32 == 0) st[0].push_back(inside(i - 31, i));
        }
        int n = st[0].size();
        for (int d = 1, k = 1; 2 * d <= n; d *= 2, ++k) {
            auto& t = st.emplace_back(n - 2 * d + 1);
            auto& p = st[k - 1];
            for (int i = 0; i < ssize(t); ++i) t[i] = min(p[i], p[i + d]);
        }
    }

    int inside(int l, int r) const { return a[l + countl_zero(mask[r] << (31 - r + l))]; }
    int query(int l, int r) const {
        if (r - l < 32) return inside(l, r);
        int x = (l - 1) / 32 + 1, y = (r - 1) / 32;
        int ans = min(inside(l, l + 31), inside(r - 31, r));
        if (x >= y) return ans;
        int k = bit_width((u64)(y - x)) - 1;
        return min({ans, st[k][x], st[k][y - (1LL << k)]});
    }
};

signed main() {
    BlockRmq rmq({0, 4, 1, 3});
    cout << rmq.query(2, 3);
}
```

<a id="a4"></a>

### 01.04　右侧首个更大元素

[`data_structure/next_greater.hpp`](algo/data_structure/next_greater.hpp) · 13 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求右侧第一个严格更大元素的位置。
- **复杂度**　时间 O(n)，除答案外额外空间 O(1)。
- **限制**　没有答案的位置记 0。
- **接口**　next_greater(a) 返回下标数组。
- **思路**　从右向左，把答案本身串成单调栈。若当前候选不够大，则跳过它以及直到它的首个更大元素之前的全部下标。
- **测试**　[data_structure_static](tests/data_structure_static.cpp) · [data_structure_statistics](tests/data_structure_statistics.cpp)

```cpp
vector<int> next_greater(const vector<int>& a) {
    vector<int> p(a.size());
    for (int i = ssize(a) - 2; i > 0; --i) {
        int j = i + 1;
        while (j && a[j] <= a[i]) j = p[j];
        p[i] = j;
    }
    return p;
}

signed main() {
    cout << next_greater({0, 2, 2, 5})[1];
}
```

<a id="a5"></a>

### 01.05　一维滑窗最值

[`data_structure/sliding_window.hpp`](algo/data_structure/sliding_window.hpp) · 21 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求全部定长子区间的最小值或最大值。
- **复杂度**　时间 O(n)，除答案外额外空间 O(1)。
- **限制**　结果按左端点从 1 编号，要求 1 ≤ k ≤ n，非法长度返回 {0}。
- **接口**　window_extreme(a,k,minimum)，默认求最小值。
- **思路**　从 n % k + 1 起，每隔 k 个位置取一个 i。先在 i 左侧倒推后缀最值，再从 i 向右累积前缀最值，按右端点写回。
- **推导**　每个窗口恰含一个满足 i−1 与 n 模 k 同余的位置。以 i 结尾的答案已经由后缀得到。右端点 j 增至 i+k−1 时，写回位置 j−k+1 正好为 i，自身合并不改变结果。
- **测试**　[data_structure_static](tests/data_structure_static.cpp) · [data_structure_statistics](tests/data_structure_statistics.cpp)

```cpp
// 依次取与最后一个起点 n-k+1 模 k 同余的项，每个窗口恰含一项。
vector<int> window_extreme(const vector<int>& a, int k, bool minimum = true) {
    int n = ssize(a) - 1;
    if (k < 1 || k > n) return {0};
    vector<int> b(n - k + 2);
    auto best = [&](int x, int y) { return minimum ? min(x, y) : max(x, y); };

    for (int i = n % k + 1; i < ssize(b); i += k) {
        b[i] = a[i];
        for (int j = i - 1; j > max(0LL, i - k); --j) b[j] = best(a[j], b[j + 1]);
        for (int j = i + 1; j < i + k; ++j) {
            b[i] = best(b[i], a[j]);
            if (j >= k) b[j - k + 1] = best(b[j - k + 1], b[i]);
        }
    }
    return b;
}

signed main() {
    cout << window_extreme({0, 2, 1, 4}, 2, false)[2];
}
```

<a id="a6"></a>

### 01.06　二维滑窗最值

[`data_structure/sliding_window_2d.hpp`](algo/data_structure/sliding_window_2d.hpp) · 47 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求所有 h 行 w 列子矩形的最小值或最大值。
- **复杂度**　时间 O(nm)，输出占 O((n−h+1)(m−w+1))，另用 O(m−w+1) 空间。
- **限制**　结果按左上角从 1 编号，窗口必须能放进矩阵，否则返回 {{0}}。
- **接口**　window_extreme_2d(a,h,w,minimum)，默认求最小值。
- **思路**　横向压每行。纵向从 n % h + 1 起，每隔 h 行原位合并前后缀。按行号递增处理，末尾 h−1 行各用一次，借第 0 行暂存。
- **推导**　每个窗口恰含一个分界行 i。先从 i 向上倒推，下方各行仍保留横向最值。再从 i 向下累积，只改写行号不超过 i 的答案。最后一轮 i=n−h+1，余下 h−1 行不会再作起点。
- **测试**　[data_structure_static](tests/data_structure_static.cpp) · [data_structure_statistics](tests/data_structure_statistics.cpp)

```cpp
// 依次取与最后一个起点 n-k+1 模 k 同余的项，每个窗口恰含一项。
vector<int> window_extreme(const vector<int>& a, int k, bool minimum = true) {
    int n = ssize(a) - 1;
    if (k < 1 || k > n) return {0};
    vector<int> b(n - k + 2);
    auto best = [&](int x, int y) { return minimum ? min(x, y) : max(x, y); };

    for (int i = n % k + 1; i < ssize(b); i += k) {
        b[i] = a[i];
        for (int j = i - 1; j > max(0LL, i - k); --j) b[j] = best(a[j], b[j + 1]);
        for (int j = i + 1; j < i + k; ++j) {
            b[i] = best(b[i], a[j]);
            if (j >= k) b[j - k + 1] = best(b[j - k + 1], b[i]);
        }
    }
    return b;
}

vector<vector<int>> window_extreme_2d(const vector<vector<int>>& a, int h, int w,
                                      bool minimum = true) {
    if (h < 1 || h >= ssize(a) || w < 1 || w >= ssize(a[1])) return {{0}};
    int n = ssize(a) - 1, t = n - h + 1;
    vector<vector<int>> b(t + 1);
    for (int i = 1; i <= t; ++i) b[i] = window_extreme(a[i], w, minimum);
    auto join = [&](int x, int y) {
        if (y > t) b[0] = window_extreme(a[y], w, minimum), y = 0;
        for (int j = 1; j < ssize(b[x]); ++j) {
            int& u = b[x][j];
            u = minimum ? min(u, b[y][j]) : max(u, b[y][j]);
        }
    };
    // 取与 t 模 h 同余的行，必须递增处理，保证后面的行仍是原值。
    for (int i = n % h + 1; i <= t; i += h) {
        for (int j = i - 1; j > max(0LL, i - h); --j) join(j, j + 1);
        for (int j = i + 1; j < i + h; ++j) {
            join(i, j);
            if (j >= h && j - h + 1 < i) join(j - h + 1, i);
        }
    }
    b[0].assign(b[1].size(), 0);
    return b;
}

signed main() {
    auto b = window_extreme_2d({{}, {0, 2, 4}, {0, 3, 1}}, 2, 1);
    cout << b[1][2];
}
```

<a id="a7"></a>

### 01.07　可删大根堆

[`data_structure/erasable_heap.hpp`](algo/data_structure/erasable_heap.hpp) · 32 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　插入值、删除指定值的一个副本、取最大值。
- **复杂度**　共 q 次操作，均摊每次 O(log(q+1))，单次清理最坏 O(q log(q+1))，空间 O(q)。
- **限制**　erase 的值必须存在，空堆 top 和 pop 返回 nullopt。
- **接口**　ErasableHeap，push(x)，erase(x)，top()，pop()，size()。
- **思路**　用插入堆减删除堆表示现存元素。新操作能与另一堆顶抵消时直接弹出，其余延迟到查询时成对消去。
- **测试**　[data_structure_static](tests/data_structure_static.cpp) · [data_structure_statistics](tests/data_structure_statistics.cpp)

```cpp
struct ErasableHeap {
    priority_queue<int> a, b;
    void push(int x) {
        if (!b.empty() && b.top() == x)
            b.pop();
        else
            a.push(x);
    }
    void erase(int x) {
        if (a.top() == x)
            a.pop();
        else
            b.push(x);
    }
    int size() const { return a.size() - b.size(); }
    optional<int> top() {
        while (!b.empty() && a.top() == b.top()) a.pop(), b.pop();
        if (a.empty()) return nullopt;
        return a.top();
    }
    optional<int> pop() {
        auto x = top();
        if (x) a.pop();
        return x;
    }
};

signed main() {
    ErasableHeap h;
    h.push(-1);
    cout << *h.pop();
}
```

<a id="a8"></a>

### 01.08　并查集

[`data_structure/dsu.hpp`](algo/data_structure/dsu.hpp) · 24 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　维护元素所在集合与集合大小。
- **复杂度**　初始化时间和空间 O(n)，单次均摊 O(α(n))。
- **限制**　元素为 1..n，不支持撤销。
- **接口**　Dsu(n)，unite(u,v) 返回是否合并，same(u,v)、size(u)、find(u) 查询。
- **思路**　根存负大小，小集合并入大集合，递归深度至多为对数级。查找返回时把路径上的点直接接到根。
- **测试**　[core](tests/core.cpp) · [data_structure_potentials](tests/data_structure_potentials.cpp)

```cpp
struct Dsu {
    // 根存负的集合大小，非根存父节点。
    vector<int> p;
    explicit Dsu(int n) : p(n + 1, -1) {}

    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    int size(int x) { return -p[find(x)]; }
    bool same(int u, int v) { return find(u) == find(v); }
    bool unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return false;
        if (p[u] > p[v]) swap(u, v);
        p[u] += p[v];
        p[v] = u;
        return true;
    }
};

signed main() {
    Dsu d(3);
    d.unite(1, 2);
    cout << d.size(1);
}
```

<a id="a9"></a>

### 01.09　模差并查集

[`data_structure/relation_dsu.hpp`](algo/data_structure/relation_dsu.hpp) · 38 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　维护模 k 的差值约束并检测矛盾。
- **复杂度**　初始化时间和空间 O(n)，单次均摊 O(α(n))。
- **限制**　1 ≤ k ≤ LLONG_MAX，0 ≤ d &lt; k。冲突返回 false，不改变已知关系。
- **接口**　RelationDsu(n,k)，unite(x,y,d) 约束 x 减 y 等于 d，relation(x,y) 未知为 -1。
- **思路**　存自身减父亲的模差，压缩路径时逐边相加。根间差为 d−d[x]+d[y]，挂接方向反转时取负。
- **推导**　对 0 ≤ x &lt; k、0 ≤ y ≤ k，x−y 在 [−k,k) 内，负时加 k。用减去 k−v 表示加 v，避免两数相加溢出。根相同则需要的根间差必须为零，模数为 1 也要区分尚不连通的点。
- **测试**　[data_structure_dsu](tests/data_structure_dsu.cpp) · [data_structure_potentials](tests/data_structure_potentials.cpp)
- **整题**　[data_structure_dictionary](examples/data_structure_dictionary.cpp) · [data_structure_food_chain](examples/data_structure_food_chain.cpp)

```cpp
struct RelationDsu {
    int k;
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;
    RelationDsu(int n, int k) : k(k), t(n + 1) {}

    int sub(int x, int y) const { return x - y + (x < y ? k : 0); }
    pair<int, int> find(int x) {
        auto& [p, d] = t[x];
        if (p < 0) return {x, 0};
        auto [r, v] = find(p);
        return {p = r, d = sub(d, k - v)};
    }
    int relation(int x, int y) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        return a == b ? sub(u, v) : -1;
    }
    bool unite(int x, int y, int w) {
        assert(0 <= w && w < k);
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        w = sub(w, sub(u, v));
        if (a == b) return !w;
        if (t[a].p < t[b].p) swap(a, b), w = sub(0, w);
        t[b].p += t[a].p;
        t[a] = {b, w};
        return true;
    }
};

signed main() {
    RelationDsu d(3, 3);
    d.unite(1, 2, 1);
    cout << d.relation(1, 2);
}
```

<a id="a10"></a>

### 01.10　队列带权并查集

[`data_structure/queue_dsu.hpp`](algo/data_structure/queue_dsu.hpp) · 36 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　队列拼接与查询两点之间的人数。
- **复杂度**　初始化时间和空间 O(n)，单次均摊 O(α(n))。
- **限制**　同队拼接返回 false，异队查询返回 −1，同点返回 0。
- **接口**　QueueDsu(n)，append(x,y) 把 x 队接到 y 队后，between(x,y) 求间隔。find(x) 返回根 r 和相对它的位移，再加 t[r].d 得从 0 起的队内位置。
- **思路**　根记队内位置，非根记相对父亲的位移。拼接时先将后队根的位置加上前队长度，再按大小挂接。
- **推导**　根未必在队首。find(x) 返回根 r 与相对根的位移 v，队内位置从 0 开始，等于 v+t[r].d。两人同队时根的位置相消。先更新拼接后的根位置，再按大小决定方向。
- **测试**　[data_structure_dsu](tests/data_structure_dsu.cpp) · [data_structure_potentials](tests/data_structure_potentials.cpp)
- **整题**　[data_structure_queue](examples/data_structure_queue.cpp)

```cpp
struct QueueDsu {
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;
    QueueDsu(int n) : t(n + 1) {}

    // find 返回根和相对根的位移，根的 d 单独记其队内位置。
    pair<int, int> find(int x) {
        auto& [p, d] = t[x];
        if (p < 0) return {x, 0};
        auto [r, v] = find(p);
        return {p = r, d += v};
    }
    bool append(int x, int y) {
        x = find(x).first;
        y = find(y).first;
        if (x == y) return false;
        t[x].d -= t[y].p;
        if (t[x].p < t[y].p) swap(x, y);
        t[y].p += t[x].p;
        t[x] = {y, t[x].d - t[y].d};
        return true;
    }
    int between(int x, int y) {
        auto [a, i] = find(x);
        auto [b, j] = find(y);
        return a == b ? max(0LL, abs(i - j) - 1) : -1;
    }
};

signed main() {
    QueueDsu d(3);
    d.append(1, 2);
    cout << d.between(1, 2);
}
```

<a id="a11"></a>

### 01.11　稀疏异或带权并查集

[`data_structure/xor_dsu.hpp`](algo/data_structure/xor_dsu.hpp) · 40 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　任意整数编号的异或关系，支持在线区间约束。
- **复杂度**　均摊时间 O(log(n+1))，空间 O(n)，n 为已访问编号数。
- **限制**　首次访问自动建点，冲突返回 false，未知返回 nullopt。
- **接口**　XorDsu，unite(x,y,v)，difference(x,y)。
- **思路**　键在线编号，向根压缩时累积异或。闭区间 [l,r] 对应前缀 l−1 与 r，l 为 LLONG_MIN 时另留左哨兵。
- **测试**　[data_structure_dsu](tests/data_structure_dsu.cpp) · [data_structure_potentials](tests/data_structure_potentials.cpp)
- **整题**　[data_structure_xor](examples/data_structure_xor.cpp)

```cpp
struct XorDsu {
    map<int, int> id;
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;

    pair<int, int> root(int i) {
        auto& [p, d] = t[i];
        if (p < 0) return {i, 0};
        auto [r, v] = root(p);
        return {p = r, d ^= v};
    }
    auto find(int x) {
        auto [it, fresh] = id.try_emplace(x, t.size());
        if (fresh) t.emplace_back();
        return root(it->second);
    }
    optional<int> difference(int x, int y) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        if (a != b) return nullopt;
        return u ^ v;
    }
    bool unite(int x, int y, int w) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        if (a == b) return (u ^ v) == w;
        if (t[a].p < t[b].p) swap(a, b);
        t[b].p += t[a].p;
        t[a] = {b, u ^ v ^ w};
        return true;
    }
};

signed main() {
    XorDsu d;
    d.unite(0, 8, 7);
    cout << *d.difference(0, 8);
}
```

<a id="a12"></a>

### 01.12　离散化

[`data_structure/ranks.hpp`](algo/data_structure/ranks.hpp) · 20 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　将任意有符号整数映射为连续的有序编号。
- **复杂度**　时间 O(n log n)，空间 O(n)。
- **限制**　输入数组第 0 项占位，相等值共用编号。
- **接口**　Ranks(a) 的 id[i] 是秩，value[id[i]] 还原值，size() 返回不同值个数。
- **思路**　把 value 暂作下标表，按原值排序。正序取出第 i 个下标时，不同值至多 i 个，所以可直接把去重值覆写到已经读过的位置。
- **测试**　[data_structure_statistics](tests/data_structure_statistics.cpp) · [offline_mo](tests/offline_mo.cpp)

```cpp
struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

signed main() {
    Ranks r({0, 9, -5, 9});
    cout << r.id[3];
}
```

<a id="a13"></a>

### 01.13　拉链哈希表

[`data_structure/hash_table.hpp`](algo/data_structure/hash_table.hpp) · 49 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　无符号整数键到整数值的映射。
- **复杂度**　建 b 桶 O(b)。固定键序列、均匀奇乘数下查改期望均摊 O(1)，最坏和清空 O(n+1)。n 为当前项数，N 为历史最多项数，空间 O(b+N)。
- **限制**　初始桶数 b 正。最坏可碰撞成一条链。扩容使旧引用失效。
- **接口**　HashTable h(b)，可再传固定种子。h[key]，contains(key)，get(key) 缺失返回 0，clear()。
- **思路**　键乘随机奇数，再取与桶数乘积的高 64 位。冲突比完整键。项数超过桶数就翻倍重挂。稀疏清表只扫节点。
- **测试**　[data_structure_static](tests/data_structure_static.cpp) · [data_structure_statistics](tests/data_structure_statistics.cpp)

```cpp
struct HashTable {
    struct Node {
        u64 key;
        int value, next;
    };
    vector<int> head;
    vector<Node> nodes;

    inline static mt19937_64 gen{
        u64(chrono::steady_clock::now().time_since_epoch().count())};
    u64 mul;
    HashTable(int n, u64 seed = gen()) : head(n), mul(seed | 1) {
        assert(n > 0);
        nodes.reserve(n + 1);
        nodes.emplace_back();
    }
    int bucket(u64 x) const { return u128(x * mul) * head.size() >> 64; }
    int find(u64 x) const {
        for (int i = head[bucket(x)]; i; i = nodes[i].next)
            if (nodes[i].key == x) return i;
        return 0;
    }
    bool contains(u64 x) const { return find(x); }
    int get(u64 x) const { return nodes[find(x)].value; }
    int& operator[](u64 x) {
        if (int i = find(x)) return nodes[i].value;
        int n = ssize(nodes);
        nodes.emplace_back(x, 0, exchange(head[bucket(x)], n));
        if (n > ssize(head)) {
            head.assign(head.size() * 2, 0);
            for (int i = 1; i < ssize(nodes); ++i)
                nodes[i].next = exchange(head[bucket(nodes[i].key)], i);
        }
        return nodes.back().value;
    }
    void clear() {
        if (nodes.size() * 4 >= head.size())
            ranges::fill(head, 0);
        else
            for (auto& a : nodes) head[bucket(a.key)] = 0;
        nodes.resize(1);
    }
};

signed main() {
    HashTable h(101);
    h[5]++;
    cout << h.get(5);
}
```

<a id="a14"></a>

### 01.14　树状数组与前缀二分

[`data_structure/fenwick.hpp`](algo/data_structure/fenwick.hpp) · 32 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　单点加、区间和、查找前缀和达到指定值的首个位置。
- **复杂度**　初始化时间和空间 O(n)，各操作 O(log(n+1))。
- **限制**　T 为支持所用运算的数值类型，不含 bool。整数查询只要求真值可表示。二分另要求各项非负、全部前缀和可表示。
- **接口**　Fenwick(n) 默认 64 位。BasicFenwick&lt;T&gt; 指定类型。add(i,x)，sum(r)，sum(l,r)，lower_bound(k) 无解返回 n+1。
- **思路**　最低位划分前缀。二分试跳 d 时，已跳过的长度是 2d 的倍数，下一块恰好包含 d 项。
- **推导**　只需前缀或区间和可以略去 lower_bound。只用 int 且无需泛型时，可把 T 和 U 分别换成 int 和 u64。若还保证每个中间块和求和过程都不溢出，可直接按有符号整数累加。
- **测试**　[core](tests/core.cpp) · [data_structure_fenwick](tests/data_structure_fenwick.cpp)
- **整题**　[tree_werewolf](examples/tree_werewolf.cpp)

```cpp
template <class T> struct BasicFenwick {
    // 整数在同宽无符号类型里加减，允许中间块越界后抵消。
    using U = conditional_t<signed_integral<T>, make_unsigned<T>, type_identity<T>>::type;
    int n;
    vector<T> bit;
    explicit BasicFenwick(int n) : n(n), bit(n + 1) {}

    void add(int i, T v) {
        assert(1 <= i && i <= n);
        for (; i <= n; i += i & -i) bit[i] += U(v);
    }
    T sum(int i) const {
        U s = 0;
        for (; i > 0; i &= i - 1) s += bit[i];
        return s;
    }
    T sum(int l, int r) const { return l > r ? 0 : U(sum(r)) - sum(l - 1); }
    // 单点值非负，找首个前缀和达到 k 的位置，无解返回 n+1。
    int lower_bound(T k) const {
        int p = 0;
        for (int d = bit_floor((u64)n); d; d >>= 1)
            if (p + d <= n && bit[p + d] < k) k -= bit[p += d];
        return p + 1;
    }
};
using Fenwick = BasicFenwick<int>;

signed main() {
    Fenwick f(3);
    f.add(2, 7);
    cout << f.lower_bound(5);
}
```

<a id="a15"></a>

### 01.15　区间加树状数组

[`data_structure/range_fenwick.hpp`](algo/data_structure/range_fenwick.hpp) · 30 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　一维区间加与区间和。
- **复杂度**　初始化时间和空间 O(n)，主数组 16 ceil(n/2) 字节。各操作 O(log(n+1))。
- **限制**　初始全零，内部按模 2^64 计算，查询的真实结果须在有符号 64 位内。
- **接口**　RangeFenwick(n)，add(l,r,v)，sum(i)，sum(l,r)。
- **思路**　按零基差分坐标 p 把相邻两点存到同一格，维护增量和增量乘 p。前缀 x 多取的差分点 p=x 恰好乘零。
- **推导**　差分点 p 表示从位置 p+1 起每项加 v。对前 x 项贡献 (x−p)v。更新用 p 除以二的下取整，查询用 x 除以二的上取整。若 x 为奇数，会额外读到 p=x，对结果无影响。
- **测试**　[data_structure_fenwick](tests/data_structure_fenwick.cpp)

```cpp
struct RangeFenwick {
    int n;
    vector<array<u64, 2>> bit;
    explicit RangeFenwick(int n) : n(n), bit((n + 1) / 2) {}
    void add(int l, int r, int v) {
        assert(1 <= l && l <= r && r <= n);
        u64 w = v;
        for (int p : {l - 1, r}) {
            for (int i = p / 2; i < ssize(bit); i |= i + 1) {
                bit[i][0] += w;
                bit[i][1] += w * p;
            }
            w = -w;
        }
    }
    int sum(int x) const {
        // 两个差分点一组。奇数前缀多取的点恰好乘零。
        u64 s = 0;
        for (int i = (x + 1) / 2; i > 0; i &= i - 1)
            s += bit[i - 1][0] * x - bit[i - 1][1];
        return s;
    }
    int sum(int l, int r) const { return sum(r) - (u64)sum(l - 1); }
};

signed main() {
    RangeFenwick f(5);
    f.add(1, 3, 2);
    cout << f.sum(1, 5);
}
```

<a id="a16"></a>

### 01.16　二维树状数组

[`data_structure/fenwick_2d.hpp`](algo/data_structure/fenwick_2d.hpp) · 29 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　网格单点加与子矩形求和。
- **复杂度**　初始化时间和空间 O(nm+1)，单次 O(log(n+2) log(m+2))。
- **限制**　非负尺寸，n×m 个元素可分配。初始全零，行列从 1 起。内部按模 2^64 加减，真实答案须在有符号 64 位内。
- **接口**　Fenwick2D(n,m)，add(x,y,v)，sum(x,y)，sum(a,b,c,d)。
- **思路**　连续存放网格。每一维先清右端最低位到两端的公共前缀，再清左端。跳过两条路径的相同部分。
- **推导**　在 r&gt;l 时清 r 的最低位，最后一次会消去最高不同位。再清 l 到同一位置，余下的公共高位不用访问。两维用同一个过程，符号相乘就是四角容斥。
- **测试**　[data_structure_fenwick](tests/data_structure_fenwick.cpp)

```cpp
struct Fenwick2D {
    int n, m;
    vector<u64> bit;
    Fenwick2D(int n, int m) : n(n), m(m), bit(n * m) {}
    void add(int x, int y, int v) {
        assert(x > 0 && y > 0);
        for (int i = x - 1; i < n; i |= i + 1)
            for (int j = y - 1; j < m; j |= j + 1) bit[i * m + j] += v;
    }
    int sum(int a, int b, int c, int d) const {
        // 先清到最高不同位，再清另一端。剩余路径重合，正负抵消。
        auto walk = [](u64 l, u64 r, auto f) {
            u64 s = 0;
            while (r > l) s += f(r - 1), r &= r - 1;
            while (l > r) s -= f(l - 1), l &= l - 1;
            return s;
        };
        return walk(a - 1, c, [&](int i) {
            return walk(b - 1, d, [&](int j) { return bit[i * m + j]; });
        });
    }
    int sum(int x, int y) const { return sum(1, 1, x, y); }
};

signed main() {
    Fenwick2D f(2, 3);
    f.add(1, 2, 4);
    cout << f.sum(1, 1, 2, 3);
}
```

<a id="a17"></a>

### 01.17　二维区间加树状数组

[`data_structure/range_fenwick_2d.hpp`](algo/data_structure/range_fenwick_2d.hpp) · 39 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在线矩形加和矩形求和。
- **复杂度**　初始化 O(nm+1)。主数组每 2×2 格用 32 字节，每个压缩行最多多一组。单次 O(log(n+2) log(m+2))。
- **限制**　非负尺寸，内部按模 2^64 计算，答案须在有符号 64 位内。无行或无列时只查空前缀，更新传合法非空矩形。
- **接口**　RangeFenwick2D(n,m)，add(a,b,c,d,v)，sum(x,y)，sum(a,b,c,d)。
- **思路**　对四角做差分。把相邻两行两列的差分点合并存储，按原坐标展开贡献，多取的行或列会乘零。
- **推导**　从零起算差分坐标 (p,q)，增量 v 对前缀 (x,y) 的贡献为 (x−p)(y−q)v。把 v、pv、qv、pqv 存在折半后的坐标。额外读到的 p=x 或 q=y 项贡献为零。要省掉行末填充，直接令 w=(m+1)/2。
- **测试**　[data_structure_fenwick](tests/data_structure_fenwick.cpp)

```cpp
struct RangeFenwick2D {
    int n, m, w;
    static int half(int x) { return (u64(x) + 1) / 2; }
    vector<array<u64, 4>> bit;
    // 宽矩阵用奇数跨度，减少按列访问时的缓存冲突。
    RangeFenwick2D(int n, int m) : n(n), m(m), w(half(m) | (m > 4)), bit(half(n) * w) {}
    void add(int a, int b, int c, int d, int v) {
        assert(1 <= a && a <= c && c <= n && 1 <= b && b <= d && d <= m);
        for (int x : {a - 1, c})
            for (int y : {b - 1, d}) {
                u64 u = (x == c) ^ (y == d) ? 0ULL - v : v;
                array<u64, 4> z{u, u * x, u * y, u * x * y};
                for (int i = x / 2; i < half(n); i |= i + 1)
                    for (int j = y / 2; j < w; j |= j + 1) {
                        auto& t = bit[i * w + j];
                        for (int k = 0; k < 4; ++k) t[k] += z[k];
                    }
            }
    }
    int sum(int x, int y) const {
        // 差分点按 2×2 分组。多取的行或列各有一个为零的因子。
        array<u64, 4> s{};
        for (int i = half(x); i > 0; i &= i - 1)
            for (int j = half(y); j > 0; j &= j - 1) {
                auto& t = bit[(i - 1) * w + j - 1];
                for (int k = 0; k < 4; ++k) s[k] += t[k];
            }
        return (s[0] * x - s[1]) * y - s[2] * x + s[3];
    }
    int sum(int a, int b, int c, int d) const {
        return (u64)sum(c, d) - sum(a - 1, d) - sum(c, b - 1) + sum(a - 1, b - 1);
    }
};

signed main() {
    RangeFenwick2D f(3, 3);
    f.add(1, 1, 2, 3, 5);
    cout << f.sum(2, 2);
}
```

<a id="a18"></a>

### 01.18　有符号整数稳定基数排序

[`data_structure/radix_sort.hpp`](algo/data_structure/radix_sort.hpp) · 19 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按二元组第一项升序，保留等键的相对顺序。
- **复杂度**　固定 64 位键至多六趟，时间 O(n+2048)，另用 n 对缓冲及 2048 个计数。
- **限制**　列表无占位。两个 vector 必须不同。键与附带数据都是 int。
- **接口**　radix_sort(a,b) 原地排 a，b 为可重复使用的工作空间。
- **思路**　翻转符号位后按无符号数比较。把各键与首键异或，再按位或。若当前 11 位全为零，跳过这一趟。计数转成桶尾后倒序分发，保持稳定。
- **推导**　二进制补码转无符号数后，负数在后。只翻转最高位即可把负数移到最前，两组内部顺序不变。桶尾先减后写，同时从后向前读，避免打乱低位已经排好的相对次序。
- **测试**　[offline_dominance](tests/offline_dominance.cpp)

```cpp
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

signed main() {
    vector<pair<int, int>> a{{1, 0}, {-1, 2}}, b;
    radix_sort(a, b);
}
```

<a id="a19"></a>

### 01.19　离线二维差分与求和

[`data_structure/offline_rectangle_sum.hpp`](algo/data_structure/offline_rectangle_sum.hpp) · 79 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　稀疏坐标矩形加，统一修改后求矩形和。
- **复杂度**　两类操作合计 N，时间 O(N log(N+2))，空间 O(N+2048)，固定字长每轴至多六趟分发。
- **限制**　有序的有符号 64 位闭矩形，含边界整数点。只要求每个查询的最终值在 i128 内。
- **接口**　offline_rectangle_sum(updates,queries)，修改为 (x1,y1,x2,y2,v)，查询去掉 v，按原序返回 i128 列表。
- **思路**　两轴各扫两倍端点，按编号稳定处理等坐标。纵轴把查询之间的修改压成一槽，树状数组存四项系数。所有中间值取低 128 位。
- **推导**　把矩形视为 (左端−1,右端]，先转 u128 再减。按负编号、正编号顺序放入端点，稳定排序时同坐标的左查询早于修改，右查询晚于修改。修改角 (x,y) 权 w 对前缀 (X,Y) 贡献 w(X−x)(Y−y)，故累加 w、wx、wy、wxy 即可。
- **测试**　[data_structure_fenwick](tests/data_structure_fenwick.cpp)

```cpp
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

inline vector<i128> offline_rectangle_sum(const vector<array<int, 5>>& updates,
                                          const vector<array<int, 4>>& queries) {
    int m = updates.size(), n = m + queries.size();
    // 负编号表示左端之前。坐标相等时，查询左端、修改、查询右端依次出现。
    auto at = [&](int i, int d) {
        int k = abs(i);
        d += 2 * (i > 0);
        return k <= m ? updates[k - 1][d] : queries[k - m - 1][d];
    };
    vector<pair<int, int>> a, b;
    auto sweep = [&](int d) -> auto& {
        a.clear();
        a.reserve(2 * n);
        for (int i = -n; i <= n; ++i)
            if (i) a.emplace_back(at(i, d), i);
        radix_sort(a, b);
        return a;
    };
    vector<int> pos(2 * n + 1);
    int h = 0;
    bool last = false;
    for (auto [y, j] : sweep(1)) {
        bool add = abs(j) <= m;
        if (add && !last) ++h;
        pos[n + j] = h;
        last = add;
    }
    h -= last; // 连续修改共用一槽，最后一个查询之后的修改均无贡献。
    vector<array<u128, 4>> bit(h + 1);
    vector<i128> ans(queries.size());
    for (auto [x, i] : sweep(0)) {
        int k = abs(i);
        u128 X = u128(x) - (i < 0);
        for (int j : {-k, k}) {
            int t = pos[n + j];
            u128 Y = u128(at(j, 1)) - (j < 0);
            if (k <= m) {
                u128 v = updates[k - 1][4];
                if (i != j) v = -v;
                for (; t <= h; t += t & -t) {
                    auto& [s, sx, sy, sxy] = bit[t];
                    s += v;
                    sx += v * X;
                    sy += v * Y;
                    sxy += v * X * Y;
                }
            } else {
                int q = k - m - 1;
                array<u128, 4> total{};
                for (; t; t -= t & -t)
                    for (int w = 0; w < 4; w++) total[w] += bit[t][w];
                auto [s, sx, sy, sxy] = total;
                u128 z = (s * X - sx) * Y - sy * X + sxy;
                ans[q] += i == j ? z : -z;
            }
        }
    }
    return ans;
}

signed main() {
    auto a = offline_rectangle_sum({{1, 1, 3, 3, 2}}, {{2, 2, 3, 3}});
    cout << (a[0] == 8);
}
```

<a id="a20"></a>

### 01.20　子区间最小值之和

[`data_structure/subarray_minimum_sums.hpp`](algo/data_structure/subarray_minimum_sums.hpp) · 36 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　查询 [l,r] 中所有非空子数组的最小值之和。
- **复杂度**　时间 O((n+q) log(n+1))，空间 O(n+q)。
- **限制**　一基非空闭区间，静态数组，最终答案须在 i128 内。
- **接口**　subarray_minimum_sums(a,queries)，按询问列表顺序返回 i128 列表。
- **思路**　双向单调栈算前后缀内的总和。按右端挂询问，弹栈时改指向当前位置，从左端沿正向指针找区间最小点。分左、右和跨点三部分。
- **推导**　令 p 是 [l,r] 的最小位置，A[i] 是前缀所有子数组最小值之和。固定右端 j∈[p,r]，起点从 1 到 p 的各段最小值之和恒为 A[p]−A[p−1]。于是右半贡献是 A[r]−A[p] 再减 (r−p) 倍这个差，左半对称，跨点有 (p−l+1)(r−p+1) 项。
- **测试**　[data_structure_fenwick](tests/data_structure_fenwick.cpp)
- **整题**　[data_structure_subarray_minimum](examples/data_structure_subarray_minimum.cpp)

```cpp
inline vector<i128> subarray_minimum_sums(const vector<int>& a,
                                          const vector<array<int, 2>>& queries) {
    int n = ssize(a) - 1;
    vector<int> head(n + 1, -1), up(n + 1);
    vector<i128> ans(queries.size());
    for (int i = 0; i < ssize(queries); ++i) ans[i] = exchange(head[queries[i][1]], i);
    vector<u128> A(n + 2), B(n + 2);
    for (int d : {-1, 1}) {
        auto& s = d == 1 ? A : B;
        int end = d == 1 ? 0 : n + 1;
        for (int i = end + d; i >= 1 && i <= n; i += d) {
            int j = i - d;
            // 正扫时栈内存较小下标的前驱，出栈后改指刚使它出栈的位置。
            while (j != end && a[j] >= a[i]) j = exchange(up[j], i);
            up[i] = j;
            s[i] = s[i - d] + u128(a[i]) * abs(i - j);
            if (j != end) s[i] += s[j] - s[j - d];
            if (d < 0) continue;
            for (int k = head[i], next; k >= 0; k = next) {
                next = ans[k];
                // j<l 时 i 就是区间最小值。其余从 l 只沿出栈的正向指针走。
                int l = queries[k][0], p = j < l ? i : l;
                while (up[p] > p) p = exchange(up[p], max(up[p], up[up[p]]));
                int x = p - l, y = i - p;
                ans[k] = A[i] - A[p] - y * (A[p] - A[p - 1]) + B[l] - B[p] -
                         x * (B[p] - B[p + 1]) + u128(a[p]) * (x + 1) * (y + 1);
            }
        }
    }
    return ans;
}

signed main() {
    auto a = subarray_minimum_sums({0, 3, 1}, {{1, 2}});
    cout << (a[0] == 5);
}
```

<a id="a21"></a>

### 01.21　无标记区间加与树上二分

[`data_structure/range_add_tree.hpp`](algo/data_structure/range_add_tree.hpp) · 87 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　区间加、单点赋值、区间和、最大值及前缀预算查询。
- **复杂度**　建树时间与空间 O(n)，主数组 32n 字节。操作 O(log(n+1))。
- **限制**　初值、加数和赋值参数用 int。更新后的点值可超出 int，此时各点与段和须在 i128 内，按中点向下取整划分的兄弟段最大值之差须在 u64 内，所查最大值须在 int 内。预算查询要求区间内各项非负。
- **接口**　RangeAddTree(a)，add(l,r,v)，set(i,v)，sum(l,r) 为 i128，maximum(l,r)。max_right(l,r,k) 求和不超过 k 的最右端点，首项放不下返回 l−1。
- **思路**　每个分界只存父子最大值差和全段比最大值少的总量。整段加都不变。回溯用最大值变化乘段长，减去实际增量乘覆盖长。点赋值到叶子时换成增量。
- **推导**　内点与切分点 m 一一对应。已知本段最大值 z，和就是 z 乘段长减 loss，左右最大值为 z 减各自的差。首次付不起整段才继续下探，遇付不起的叶子即停止。空段的和为零，最大值为 LLONG_MIN，预算返回 l−1。
- **测试**　[data_structure_balanced_ranges](tests/data_structure_balanced_ranges.cpp) · [data_structure_segment](tests/data_structure_segment.cpp)
- **整题**　[tree_hld](examples/tree_hld.cpp) · [tree_qtree](examples/tree_qtree.cpp)

```cpp
struct RangeAddTree {
    struct Node {
        u128 loss;
        u64 g[2];
    };
    int n;
    i128 mx = 0;
    // 每个切分点 m 只出现一次，恰好对应一个内点。
    vector<Node> tr;
    explicit RangeAddTree(const vector<int>& a) : n(max<int>(0, ssize(a) - 1)), tr(n) {
        i128 sum = 0;
        auto build = [&](auto&& f, int l, int r) -> int {
            if (l == r) return sum += a[l], a[l];
            auto before = sum;
            int m = (l + r) >> 1, x = f(f, l, m), y = f(f, m + 1, r), z = max(x, y);
            tr[m] = {u128(z) * (r - l + 1) - (sum - before), u64(z) - x, u64(z) - y};
            return z;
        };
        if (n) mx = build(build, 1, n);
    }
    // loss=区间长乘区间最大值减去区间和。整段加无需改写节点。
    template <bool point = false> void add(int a, int b, int d) {
        if (a > b) return;
        u128 v = d;
        auto go = [&](auto&& f, int l, int r, i128 z) -> i128 {
            if (a <= l && r <= b) {
                // 点赋值在叶子取到旧值后转成差，回溯时仍是加法。
                if (point) v -= z;
                return z + v;
            }
            int m = (l + r) >> 1;
            auto& u = tr[m];
            i128 x = z - u.g[0], y = z - u.g[1];
            if (a <= m) x = f(f, l, m, x);
            if (m < b) y = f(f, m + 1, r, y);
            i128 h = max(x, y);
            u.loss +=
                (u128(h) - z) * (r - l + 1) - v * (point ? 1 : min(r, b) - max(l, a) + 1);
            u.g[0] = h - x;
            u.g[1] = h - y;
            return h;
        };
        mx = go(go, 1, n, mx);
    }
    void set(int i, int v) { add<true>(i, i, v); }
    int walk(int a, int b, auto accept) const {
        if (a > b) return a - 1;
        auto go = [&](auto&& f, int l, int r, i128 z) -> bool {
            while (l < r) {
                int m = (l + r) >> 1;
                auto& u = tr[m];
                if (a <= l && r <= b && accept(u128(z) * (r - l + 1) - u.loss, z))
                    return true;
                if (b <= m)
                    r = m, z -= u.g[0];
                else {
                    if (a <= m && !f(f, l, m, z - u.g[0])) return false;
                    l = m + 1;
                    z -= u.g[1];
                }
            }
            return accept(z, z) || (b = l - 1, false);
        };
        go(go, 1, n, mx);
        return b;
    }
    i128 sum(int l, int r) const {
        u128 s = 0;
        walk(l, r, [&](i128 x, i128) { return s += x, true; });
        return s;
    }
    int maximum(int l, int r) const {
        i128 z = LLONG_MIN;
        walk(l, r, [&](i128, i128 x) { return z = max(z, x), true; });
        return z;
    }
    int max_right(int l, int r, i128 limit) const {
        if (limit < 0) return l - 1;
        return walk(l, r, [&](i128 x, i128) { return x <= limit && (limit -= x, true); });
    }
};

signed main() {
    RangeAddTree t({0, 2, 3, 4});
    t.add(1, 2, 1);
    cout << t.max_right(1, 3, 7);
}
```

<a id="a22"></a>

### 01.22　翻转点压缩树

[`data_structure/binary_assign_tree.hpp`](algo/data_structure/binary_assign_tree.hpp) · 74 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　大下标范围的 0/1 区间赋值与求和。
- **复杂度**　赋值均摊、求和最坏 O(log(n+1))，total 为 O(1)。空间 O(历史最多同时存在的翻转点数+1)。
- **限制**　长度从 1 到 LLONG_MAX，初始值和赋值均为 0 或 1，默认全 1。闭区间非空。
- **接口**　BinaryAssignTree(n,initial)，assign(l,r,v)，sum(l,r)，total()。
- **思路**　只存翻转点，叶用负坐标，按最高不同位分叉。交错和的符号给出奇偶，数值恢复累计长度。赋值只重接两端，整棵废树先回收根。
- **推导**　在位置 0 补一个 0。翻转点 a,b,c,… 的交错和 s=a−b+c−…，奇数项为正，非空偶数项为负。前 x 项的 1 数为 s&gt;0 时的 x−s+1，否则为 −s。只保留一个儿子时要清掉旧父的孩子再回收，否则会重复使用。
- **测试**　[data_structure_balanced_ranges](tests/data_structure_balanced_ranges.cpp) · [data_structure_segment](tests/data_structure_segment.cpp)
- **整题**　[data_structure_assign](examples/data_structure_assign.cpp)

```cpp
struct BinaryAssignTree {
    struct Node {
        int m, s, a, b;
    };
    vector<Node> tr{{}};
    int n, root, spare = 0;
    // 废弃子树先串根，复用根时才把两个孩子串回去。
    void drop(int p) {
        if (p > 0) tr[p].m = exchange(spare, p);
    }
    explicit BinaryAssignTree(int n, int initial = 1) : n(n), root(-initial) {}
    // 负编号直接记翻转位置。交错和的符号即翻转奇偶。
    int sign(int p) const { return p > 0 ? tr[p].s : -p; }
    int mix(int x, int y) const { return x > 0 ? x - y : x + y; }
    int split(int l, int r) const { return r & -bit_floor((u64)(l ^ r)); }
    void assign(int x, int y, int v) {
        assert(v == 0 || v == 1);
        bool end = y < n;
        y += end;
        // u,w 是仍在本段的两条边界，0 表示没有。d 是 v 异或本段之前的原值。
        auto go = [&](auto&& self, int p, int u, int w, int d) -> int {
            if (!u && !w) return drop(p), 0;
            auto [m, s, a, b] = p > 0 ? tr[p] : Node{-p, -p, 0, 0};
            int l = p > 0 ? m & (m - 1) : m, r = p > 0 ? m | (m - 1) : m;
            if (!p || (x <= l && r <= y)) {
                drop(a);
                drop(b);
                m = split(x, y);
                a = d ? -u : 0;
                b = (d ^ (s > 0)) ? -w : 0;
            } else {
                m = split(min(l, u ? u : w), max(r, w ? w : u));
                if (r < m) a = exchange(p, 0), b = 0;
                if (l >= m) b = exchange(p, 0), a = 0;
                // 右侧需要左侧更新前的奇偶。
                int e = d ^ (sign(a) > 0);
                if (x < m) a = self(self, a, u, w < m ? w : 0, d);
                if (y >= m) b = self(self, b, u >= m ? u : 0, w, e);
            }
            if (!a || !b) {
                if (p > 0) tr[p] = {}, drop(p);
                return a + b;
            }
            if (p <= 0 && spare) {
                p = spare;
                spare = tr[p].m;
                drop(tr[p].a);
                drop(tr[p].b);
            }
            if (p <= 0) p = tr.size(), tr.emplace_back();
            tr[p] = {m, mix(sign(a), sign(b)), a, b};
            return p;
        };
        root = go(go, root, x, end ? y : 0, v);
    }
    int take(int p, int x) const {
        if (p <= 0) return -p <= x ? -p : 0;
        auto [m, s, a, b] = tr[p];
        if (x < m) return take(a, x);
        return mix(sign(a), take(b, x));
    }
    int prefix(int x) const {
        int s = x == n ? sign(root) : take(root, x);
        return s > 0 ? x - s + 1 : -s;
    }
    int total() const { return prefix(n); }
    int sum(int l, int r) const { return prefix(r) - prefix(l - 1); }
};

signed main() {
    BinaryAssignTree t(1000000000);
    t.assign(1, 7, 0);
    cout << t.total();
}
```

<a id="a23"></a>

### 01.23　可持久化区间加法

[`data_structure/persistent_range_add.hpp`](algo/data_structure/persistent_range_add.hpp) · 66 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从指定版本派生新区间加，查询任意版本区间和。
- **复杂度**　初始数组 O(n)，全零 O(1)。每次修改均摊时间和新增空间 O(log(n+1))，查询最坏 O(log(n+1))，不分配。
- **限制**　节点编号不超过 INT32_MAX。每次加数为有符号 64 位，最终所查的精确和在 i128 内。
- **接口**　PersistentRangeAdd(a) 或 (n) 全零，初始版本 0，add(version,l,r,v) 返回新编号，sum(version,l,r)。
- **思路**　初值单独存前缀和。路径复制只记增量，整段标记常驻。预留一段编码指向超大标记表，内部和按模 2 的 128 次方累计。
- **推导**　本层标记不传给孩子，整段取增量和，部分覆盖先算本层标记乘交长。每个新节点至多追加一份宽标记，与末项相同可复用。根表存池下标，版本号本身仍用 64 位。
- **测试**　[data_structure_persistence](tests/data_structure_persistence.cpp) · [data_structure_segment](tests/data_structure_segment.cpp)
- **整题**　[data_structure_history](examples/data_structure_history.cpp)

```cpp
struct PersistentRangeAdd {
    struct Node {
        int32_t left, right;
        int tag;
        u128 sum;
    };
    deque<Node> tr{{}};
    // 极大编码保留给旁表。每次新标记至少消耗一个池下标。
    static constexpr int key = LLONG_MAX - INT32_MAX;
    vector<i128> big;
    i128 get(int x) const { return x < key ? x : big[x - key]; }
    int pack(i128 x) {
        if (LLONG_MIN <= x && x < key) return x;
        if (big.empty() || big.back() != x) big.push_back(x);
        return key + ssize(big) - 1;
    }
    vector<int32_t> root{0};
    vector<i128> pre;
    int n;

    PersistentRangeAdd(int n) : n(n) {}
    PersistentRangeAdd(const vector<int>& a)
        : pre(a.size()), n(max<int>(0, ssize(a) - 1)) {
        for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + a[i];
    }
    int add(int version, int l, int r, int v) {
        int p = root[version];
        root.push_back(v ? modify(p, 1, n, l, r, v) : p);
        return ssize(root) - 1;
    }
    i128 sum(int version, int l, int r) const {
        return (pre.empty() ? 0 : pre[r] - pre[l - 1]) + query(root[version], 1, n, l, r);
    }

    // 初值只查前缀和，树中只存各版本的增量。
    int modify(int p, int l, int r, int a, int b, int v) {
        int q = tr.size();
        if (q > INT32_MAX) throw length_error("PersistentRangeAdd");
        auto& t = tr.emplace_back(tr[p]);
        t.sum += (u128)v * (b - a + 1);
        if (l == a && r == b)
            t.tag = pack(get(t.tag) + v);
        else {
            int m = midpoint(l, r);
            if (a <= m) t.left = modify(t.left, l, m, a, min(m, b), v);
            if (m < b) t.right = modify(t.right, m + 1, r, max(m + 1, a), b, v);
        }
        return q;
    }
    u128 query(int p, int l, int r, int a, int b) const {
        if (!p) return 0;
        auto& t = tr[p];
        if (l == a && r == b) return t.sum;
        u128 s = (u128)get(t.tag) * (b - a + 1);
        int m = midpoint(l, r);
        if (a <= m) s += query(t.left, l, m, a, min(m, b));
        if (m < b) s += query(t.right, m + 1, r, max(m + 1, a), b);
        return s;
    }
};

signed main() {
    PersistentRangeAdd t(8);
    int v = t.add(0, 2, 5, 3);
    cout << (t.sum(v, 1, 8) == 12);
}
```

<a id="a24"></a>

### 01.24　波列矩阵与前 k 大之和

[`data_structure/persistent_kth.hpp`](algo/data_structure/persistent_kth.hpp) · 88 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　静态区间第 k 小，可选求前 k 大数之和。
- **复杂度**　排序建表 O(n log(n+1))，空间 O(n log(m+1))，查询 O(log(m+1))，m 为不同值数。
- **限制**　n ≤ INT32_MAX。kth 从 1 起，top_sum 可取 0 且须启用和。查询非空合法区间。
- **接口**　PersistentKth(a,with_sums)，kth(l,r,k)，count_less(l,r,x) 统计小于 x 的数，top_sum(l,r,k) 返回 i128。
- **思路**　按秩减一从高位到低位分组。1 组从前往后写，0 组倒写，查询进 0 组时也反向映射区间。排名、计数和求和共用逐层定位。
- **推导**　令 l 先减一。两端前的 1 数为 a、b，1 组映到 (a,b]，0 组映到 (n−r+b,n−l+a]。求前 k 大之和只在整组跳过 1 时加和，故不必存 0 组的前缀和。只查排名可省 sums 和求和分支。
- **测试**　[data_structure_persistence](tests/data_structure_persistence.cpp) · [data_structure_segment](tests/data_structure_segment.cpp)

```cpp
struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

struct PersistentKth {
    int n;
    vector<int> value;
    vector<vector<int32_t>> cnt;
    vector<vector<i128>> sums;

    PersistentKth(const vector<int>& a, bool with_sums = false)
        : n(max<int>(0, ssize(a) - 1)) {
        if (n > INT32_MAX) throw length_error("PersistentKth");
        Ranks t(a);
        int h = bit_width((u64)max(0LL, t.size() - 1));
        value = move(t.value);
        cnt.resize(h);
        if (with_sums) sums.resize(h + 1);
        vector<int> b(n + 1);
        for (int d = h - 1; d >= 0; --d) {
            cnt[d].resize(n + 1);
            int l = 0, r = n;
            for (int i = 1; i <= n; ++i) {
                int x = t.id[i];
                b[(x - 1) >> d & 1 ? ++l : r--] = x;
                cnt[d][i] = l;
            }
            // 只对本层的 1 组存和。
            if (with_sums) {
                auto& s = sums[d];
                s.resize(l + 1);
                for (int i = 1; i <= l; ++i) s[i] = s[i - 1] + value[b[i]];
            }
            t.id.swap(b);
        }
    }

    // 按第 k 大选择。给出 x 时改为丢掉不小于 x 的值，k 是尚余个数。
    int walk(int l, int r, int k, optional<int> x = {}, i128* sum = nullptr) const {
        int v = 1;
        --l;
        for (int d = ssize(cnt) - 1; d >= 0; --d) {
            int a = cnt[d][l], b = cnt[d][r], u = v + (1LL << d);
            if (x ? a < b && value[u] < *x : k <= b - a) {
                v = u;
                l = a;
                r = b;
            } else {
                k -= b - a;
                if (sum) *sum += sums[d][b] - sums[d][a];
                // 0 组倒序写入，原区间的右端映到左端。
                tie(l, r) = pair{n - r + b, n - l + a};
            }
        }
        if (sum) *sum += (i128)k * value[v];
        return x ? k : value[v];
    }
    int kth(int l, int r, int k) const {
        assert(1 <= k && k <= r - l + 1);
        return walk(l, r, r - l + 2 - k);
    }
    int count_less(int l, int r, int x) const {
        return x <= value[1] ? 0 : walk(l, r, r - l + 1, x);
    }
    i128 top_sum(int l, int r, int k) const {
        assert(!sums.empty() && 0 <= k && k <= r - l + 1);
        i128 ans = 0;
        if (k) walk(l, r, k, {}, &ans);
        return ans;
    }
};

signed main() {
    PersistentKth t({0, 5, 3, 5}, true);
    cout << t.kth(1, 3, 2);
}
```

<a id="a25"></a>

### 01.25　批量持久化区间 mex

[`data_structure/persistent_mex.hpp`](algo/data_structure/persistent_mex.hpp) · 67 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在线查询静态区间未出现的最小非负整数。
- **复杂度**　全局 mex 为 M。建表时间和空间 O(n log(M+2))，查询 O(log(M+2))，前缀查询 O(1)。
- **限制**　合法非空区间。n 与预留节点的最大编号须能用 int32_t 表示。
- **接口**　PersistentMex(a)，query(l,r)。
- **思路**　答案不超过前缀 mex。先记下末次位置，只有小于前缀 mex 的值才入树。界限增长时一起补齐新值。按右、左、根的顺序写节点，省一根指针。
- **推导**　每批由右到左枚举新叶。右孩子先做，等左孩子完成才写父亲，若走到本批首项则直接向上补齐整条路径。每条记录存左侧最小末次位置，兄弟编号取补码表示刚写的是右孩子。
- **测试**　[data_structure_persistence](tests/data_structure_persistence.cpp) · [data_structure_segment](tests/data_structure_segment.cpp)

```cpp
struct PersistentMex {
    struct Node {
        int32_t id, last;
    };
    vector<Node> tr{{}}, root;

    PersistentMex(const vector<int>& a) : root(a.size()) {
        int n = ssize(a) - 1;
        if (n <= 0) return;
        if (n > INT32_MAX) throw length_error("PersistentMex");

        // 第一遍借 id 标见过的值，last 记每个前缀的 mex。
        int m = 0, k = 0;
        for (int i = 1; i <= n; ++i) {
            int x = a[i];
            if (0 <= x && x < n) {
                root[x].id = 1;
                if (x <= m) {
                    while (root[m].id) ++m;
                    k += bit_width((u64)m);
                }
            }
            root[i].last = m;
        }
        if (k + m > INT32_MAX) throw length_error("PersistentMex");
        // 每批主路径以外，值 j 额外写入的点不超过 countr_zero(j)。
        tr.reserve(k + m + 1);
        int b = 1LL << bit_width((u64)m);
        vector<Node> t(2 * b);
        root[0] = {};
        for (int i = 1; i <= n; ++i) {
            root[i].id = root[i - 1].id;
            int x = a[i], z = root[i].last;
            if (x < 0 || x >= m) continue;
            t[b + x].last = i;
            if (x >= z) continue;
            // mex 增长时补入刚越过的所有值，否则只更新当前值。
            int y = x == root[i - 1].last ? z - 1 : x, p = b >> bit_width((u64)z);
            // 右、左、根的后序。最后更新的孩子紧挨父亲，只存另一个孩子。
            for (int j = y; j >= x; --j)
                for (int u = b + j; u > p && (j == x || !(u & 1)); u /= 2) {
                    auto [s, v] = t[u ^ 1];
                    tr.push_back({u & 1 ? ~s : s, t[u & ~1LL].last});
                    t[u / 2] = {(int32_t)(tr.size() - 1), min(t[u].last, v)};
                }
            root[i].id = t[p].id;
        }
    }
    int query(int l, int r) const {
        if (l == 1) return root[r].last;
        int p = root[r].id, d = bit_width((u64)root[r].last);
        int x = 0;
        while (d--) {
            if (!p) return x << (d + 1);
            auto [s, t] = tr[p];
            x = 2 * x + (t >= l);
            if (t < l) s = ~s;
            p = s >= 0 ? s : p - 1;
        }
        return x;
    }
};

signed main() {
    PersistentMex t({0, 1, 0, 3});
    cout << t.query(1, 3);
}
```

<a id="a26"></a>

### 01.26　权值线段树合并与分裂

[`data_structure/frequency_forest.hpp`](algo/data_structure/frequency_forest.hpp) · 144 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　维护多个多重集合，支持区间移动、众数与持久化合并。
- **复杂度**　增删与分裂摊还 O(log(n+1))，查询 O(log(n+1))。合并按访问节点计，至多 O(D₁+D₂+1)，D 为不同键数。空间按池峰值计。
- **限制**　空根编号为 0，非空根编号可能为负。键在 [1,n]，每键数量非负，每根总数及实节点编号不超过 INT32_MAX。mode 需开启求和且结果在 int 内。
- **接口**　FrequencyForest&lt;&gt;(n,with_sum) 默认消耗旧根，改为 &lt;true&gt; 保留旧根。add(p,x,d)，merge(p,q)，split(p,l,r) 返回剩余与取出。query 取总数、最高频和最小众数。mode 取最高频和众数之和，mode_key 默认取最大众数。for_each 按键递增。
- **思路**　只存非空叶和分叉。默认消耗无共享的旧树并回收废点。持久化只复制改动处，大域先做保序变换以缩短两端的路径。
- **推导**　分叉 x 的最低置位 b 给出编码区间 [x−b,x+b−1]。消耗式合并每深入一次都消去一个共有的展开前缀。总摊还时间 O(合并次数 + (增删次数 + 分裂次数) log(n+1))。持久化自合并可反复访问同一棵树。
- **测试**　[data_structure_forests_deep](tests/data_structure_forests_deep.cpp) · [data_structure_frequency](tests/data_structure_frequency.cpp)
- **整题**　[data_structure_mass_change](examples/data_structure_mass_change.cpp) · [data_structure_modes](examples/data_structure_modes.cpp)

```cpp
template <bool Persistent = false> struct FrequencyForest {
    // 持久化大值域才对两端的幂次阶梯做保序变换。小值域可只留第一行的返回式。
    u64 key(int x) const {
        if (!Persistent || n <= INT32_MAX || x <= 0) return max(0LL, x);
        int m = n + (n < LLONG_MAX);
        u64 rev = -(x > m / 2), d = rev ? m - min(m, x) : x;
        u64 h = d >> 57, y = d % (1ULL << 57);
        u64 w = h ? 50 : 55, u = 3ULL << 56;
        y += min<u64>(w, bit_width(y)) << w;
        if (h) y += (1ULL << 61) + h * u;
        return y ^ rev;
    }
    struct Node {
        u64 x; // 叶存原键，分叉存右侧前缀的起点。
        int32_t a, b, c, mx;
        u64 mask() const { return a ? x ^ (x - 1) : 0; }
    };
    // 持久化池分段增长。实节点编号为正，频次一的小键可取负号直接当根。
    template <class T> using Pool = conditional_t<Persistent, deque<T>, vector<T>>;
    Pool<Node> tr{{}};
    Pool<u64> sums;
    int n, spare = 0;
    explicit FrequencyForest(int n, bool sum = true) : sums(sum), n(n) {}
    Node get(int p) const { return p < 0 ? Node{u64(-p), 0, 0, 1, 1} : tr[p]; }
    Node at(int p) const {
        auto t = get(p);
        if (!t.a) t.x = key(t.x);
        return t;
    }
    int total(int p) const { return get(p).c; }
    u64 weight(int p) const { return p < 0 ? -p : sums[p]; }
    pair<int, int> mode(int p) const {
        assert(!sums.empty());
        return {get(p).mx, weight(p)};
    }
    void drop(int p) {
        if (!Persistent && p > 0) tr[p].a = exchange(spare, p);
    }
    int put(int p, int32_t a, int32_t b, u64 x = 0, int32_t c = 0) {
        assert(c >= 0);
        if (!c && (!a || !b)) return drop(p), a + b;
        if (c == 1 && x <= INT32_MAX) return drop(p), -(int)x;
        u64 s = x;
        int32_t m = c;
        if (!x) {
            auto l = at(a), r = at(b);
            x = p ? tr[p].x : r.x & -bit_floor((u64)(r.x ^ l.x));
            c = l.c + r.c;
            m = max(l.mx, r.mx);
            if (!sums.empty())
                s = (l.mx == m ? weight(a) : 0) + (r.mx == m ? weight(b) : 0);
        }
        if (Persistent || p <= 0) p = exchange(spare, tr[spare].a);
        if (!p) {
            if (tr.size() > INT32_MAX) throw length_error("FrequencyForest");
            p = tr.size();
            tr.emplace_back();
            if (!sums.empty()) sums.emplace_back();
        }
        tr[p] = {x, a, b, c, m};
        if (!sums.empty()) sums[p] = s;
        return p;
    }
    int add(int p, int x, int d = 1) {
        assert(1 <= x && x <= n);
        return d ? merge(p, -x, d) : p;
    }
    // 第三个参数只供 add 使用，临时负键在写入儿子前才转成正式叶。
    int merge(int p, int q, int d = 1) {
        if (!q || (!p && q > 0)) return p + q;
        assert(Persistent || p < 0 || p != q);
        auto t = at(p), u = at(q);
        int c = q < 0 ? d : u.c;
        if (c > INT32_MAX - t.c) throw overflow_error("FrequencyForest");
        assert(c >= -t.c);
        if (t.mask() < u.mask()) swap(t, u), swap(p, q);
        if ((t.x ^ u.x) > t.mask()) {
            if (q < 0 && (d != 1 || q < -INT32_MAX)) q = put(0, 0, 0, -q, d);
            if (u.x < t.x) swap(p, q);
            return put(0, p, q);
        }
        if (t.mask() == u.mask()) {
            drop(q);
            if (!t.a) return put(p, 0, 0, get(p).x, t.c + c);
            t.a = merge(t.a, u.a);
            t.b = merge(t.b, u.b);
        } else if (u.x < t.x)
            t.a = merge(t.a, q, d);
        else
            t.b = merge(t.b, q, d);
        return put(p, t.a, t.b);
    }
    pair<int, int> split(int p, int l, int r) { return cut(p, key(l), key(r)); }
    pair<int, int> cut(int p, u64 l, u64 r) {
        auto t = at(p);
        u64 L = t.x & ~t.mask(), R = t.x | t.mask();
        if (R < l || r < L) return {p, 0};
        if (l <= L && R <= r) return {0, p};
        auto [a, b] = cut(t.a, l, r);
        auto [c, d] = cut(t.b, l, r);
        if (!a && !c) return {0, p};
        if (!b && !d) return {p, 0};
        return {put(p, a, c), put(0, b, d)};
    }
    int mode_key(int p, bool last = true) const {
        auto t = get(p);
        if (!t.a) return t.x;
        if (last) swap(t.a, t.b);
        return mode_key(get(t.a).mx == t.mx ? t.a : t.b, last);
    }
    array<int, 3> query(int p, int l, int r) const {
        u64 L = key(l), R = key(r);
        int c = 0, m = 0, a = 0;
        auto go = [&](auto&& self, int p) -> void {
            auto t = at(p);
            u64 d = t.mask();
            if (L <= (t.x & ~d) && (t.x | d) <= R) {
                c += t.c;
                if (t.mx > m) m = t.mx, a = p;
            } else if (t.a) {
                if (L < t.x) self(self, t.a);
                if (R >= t.x) self(self, t.b);
            }
        };
        go(go, p);
        return {c, m, mode_key(a, false)};
    }
    void for_each(int p, auto visit) const {
        const auto t = get(p);
        if (t.a)
            for_each(t.a, std::ref(visit)), for_each(t.b, std::ref(visit));
        else if (p) {
            int x = t.x;
            visit(x, t.c);
        }
    }
};

signed main() {
    FrequencyForest<> f(10);
    int p = f.add(0, 3);
    assert(f.total(p) == 1);
    cout << f.mode_key(p);
}
```

<a id="a27"></a>

### 01.27　可撤销并查集

[`data_structure/rollback_dsu.hpp`](algo/data_structure/rollback_dsu.hpp) · 37 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按快照回滚，维护连通点对数。
- **复杂度**　构造时间和空间 O(n)，查并 O(log(n+1))，快照与每次撤销成功合并 O(1)。
- **限制**　只回到当前分支上的旧快照。无序点对包含自身，总数要能用 int 表示。
- **接口**　RollbackDsu(n)，unite(x,y)，same(x,y)，size(x)，snapshot()，rollback(s)，pairs。
- **思路**　根存负大小。小根记住父亲，栈只压小根编号和原大小。回滚时用两根原大小之积扣除新增点对。
- **推导**　合并后较小集合中的点所在集合至少翻倍，因此树高至多为对数级。取消路径压缩后，恢复一次成功合并只需改回常数个字段。
- **测试**　[data_structure_offline](tests/data_structure_offline.cpp) · [data_structure_rollback](tests/data_structure_rollback.cpp)

```cpp
struct RollbackDsu {
    vector<int> p;
    vector<pair<int, int>> st;
    int pairs; // 含自身的连通无序点对数。

    RollbackDsu(int n) : p(n + 1, -1), pairs(n) { st.reserve(n); }
    int find(int x) const { return p[x] < 0 ? x : find(p[x]); }
    int size(int x) const { return -p[find(x)]; }
    bool same(int x, int y) const { return find(x) == find(y); }
    int snapshot() const { return st.size(); }
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (p[x] > p[y]) swap(x, y);
        pairs += p[x] * p[y];
        p[x] += p[y];
        st.emplace_back(y, exchange(p[y], x));
        return true;
    }
    void rollback(int t) {
        while (snapshot() > t) {
            auto [y, z] = st.back();
            st.pop_back();
            int x = exchange(p[y], z);
            p[x] -= z;
            pairs -= p[x] * z;
        }
    }
};

signed main() {
    RollbackDsu d(3);
    int s = d.snapshot();
    d.unite(1, 2);
    d.rollback(s);
}
```

<a id="a28"></a>

### 01.28　时间分治与离线连通性

[`data_structure/offline_connectivity.hpp`](algo/data_structure/offline_connectivity.hpp) · 71 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按生效时间段加入无向边，每时刻访问连通分量。
- **复杂度**　时间 O(T+n+m log(T+1) log(n+1))，另计回调。空间 O(n+m+log(T+1))。
- **限制**　时刻 1 到 T。有效期可重叠，空段忽略。每时刻含自身的连通无序点对数须在 int 内。run 按时刻递增只读访问，可重复运行。
- **接口**　OfflineConnectivity(n,T)，add(l,r,x,y)，run(visit) 按序传入时刻和并查集。
- **思路**　整段生效则合并，部分相交则交换到前缀。两子区间依次只处理该前缀。若前缀为空或已全连通，直接遍历整段时刻。
- **推导**　子调用可以重排前缀，不能丢掉其中任何边。一段有效期在同一深度至多与两个节点部分相交，向下至多再检查四次。故每段存一份，另用一份工作副本，免建时间桶。
- **测试**　[data_structure_offline](tests/data_structure_offline.cpp) · [data_structure_rollback](tests/data_structure_rollback.cpp)

```cpp
struct RollbackDsu {
    vector<int> p;
    vector<pair<int, int>> st;
    int pairs; // 含自身的连通无序点对数。

    RollbackDsu(int n) : p(n + 1, -1), pairs(n) { st.reserve(n); }
    int find(int x) const { return p[x] < 0 ? x : find(p[x]); }
    int size(int x) const { return -p[find(x)]; }
    bool same(int x, int y) const { return find(x) == find(y); }
    int snapshot() const { return st.size(); }
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (p[x] > p[y]) swap(x, y);
        pairs += p[x] * p[y];
        p[x] += p[y];
        st.emplace_back(y, exchange(p[y], x));
        return true;
    }
    void rollback(int t) {
        while (snapshot() > t) {
            auto [y, z] = st.back();
            st.pop_back();
            int x = exchange(p[y], z);
            p[x] -= z;
            pairs -= p[x] * z;
        }
    }
};

struct OfflineConnectivity {
    int n, times;
    vector<array<int, 4>> edges;

    OfflineConnectivity(int n, int t) : n(n), times(t) {}
    void add(int l, int r, int x, int y) {
        if (l <= r) edges.push_back({l, r, x, y});
    }
    void run(auto visit) const {
        if (!times) return;
        RollbackDsu d(n);
        auto e = edges;
        auto dfs = [&](auto&& self, int l, int r, int m) -> void {
            int s = d.snapshot(), k = 0;
            for (int i = 0; i < m; ++i) {
                auto [a, b, x, y] = e[i];
                if (a <= l && r <= b)
                    d.unite(x, y);
                else if (a <= r && l <= b)
                    swap(e[i], e[k++]);
            }
            // 两个子区间都只需这 k 条部分覆盖边。子调用仅重排前缀。
            if (k && d.snapshot() + 1 < n) {
                int mid = midpoint(l, r);
                self(self, l, mid, k);
                self(self, mid + 1, r, k);
            } else {
                for (int i = l - 1; i < r;) visit(++i, as_const(d));
            }
            d.rollback(s);
        };
        dfs(dfs, 1, times, e.size());
    }
};

signed main() {
    OfflineConnectivity t(3, 2);
    t.add(1, 2, 1, 3);
    t.run([](int, const auto& d) { cout << d.same(1, 3); });
}
```

<a id="a29"></a>

### 01.29　树上按颜色统计路径

[`data_structure/color_path_counts.hpp`](algo/data_structure/color_path_counts.hpp) · 38 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计每种颜色至少出现一次的无向简单路径数。
- **复杂度**　时间 O(n)。含结果用 4n+2 个整数，非递归。
- **限制**　输入为树，颜色在 [1,n]，包含单点路径。答案须能用 int 表示。
- **接口**　color_path_counts(color,edges)，边为无占位列表，按颜色返回答案。
- **思路**　沿循环邻接表遍历，将回程边槽位改存快照。对每种颜色，遇到该色单点或封闭的避色块时，立即计入它与剩余点的路径。
- **推导**　剩余点数 left[c] 减未退出点数 t 是已退出但仍未结算的点数。入子树前保存其相反数，返回时的增量 k 是紧贴儿子的避色块大小。移走这 k 点后加 k 乘剩余点数。同色单点还要算自身。
- **测试**　[data_structure_offline](tests/data_structure_offline.cpp) · [data_structure_rollback](tests/data_structure_rollback.cpp)
- **整题**　[data_structure_color_paths](examples/data_structure_color_paths.cpp)

```cpp
vector<int> color_path_counts(const vector<int>& color,
                              const vector<pair<int, int>>& edges) {
    int n = max<int>(0, ssize(color) - 1);
    vector<int> left(n + 1), next(2 * n), ans(n + 1);
    int m = 2;
    for (auto [x, y] : edges)
        for (int u : {x, y}) {
            auto& h = left[u];
            next[m] = h ? exchange(next[h], m) : (h = m);
            ++m;
        }
    int i = left[n], t = n;
    ranges::fill(left, n);
    // 树的环形邻接表给出唯一轮廓，i 的下一条弧为反向弧在表中的后继。
    // 回程弧的后继已用过，改存非正快照。left[c] 计仍未结算的点。
    for (int s = 2; s < 2 * n; ++s) {
        auto [x, y] = edges[i / 2 - 1];
        if (i & 1) swap(x, y);
        int c = color[x], j = next[i ^ 1];
        if (next[i] > 0) {
            next[i ^ 1] = t - left[c];
        } else {
            --t;
            ans[c] += left[c]--;
            c = color[y];
            int k = left[c] - t + next[i];
            left[c] -= k;
            ans[c] += k * left[c];
        }
        i = j;
    }
    if (n) ans[color[n]] += left[color[n]];
    return ans;
}

signed main() {
    cout << color_path_counts({0, 1, 2}, {{1, 2}})[1];
}
```

<a id="a30"></a>

### 01.30　扫描线求矩形并面积

[`data_structure/rectangle_union.hpp`](algo/data_structure/rectangle_union.hpp) · 59 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求连续平面上轴对齐矩形并面积。
- **复杂度**　m 个矩形，时间 O(m log(m+1))，空间 O(m)。
- **限制**　有符号 64 位坐标，允许端点颠倒和退化。连续面积最大 (2⁶⁴−1)²。
- **接口**　rectangle_union_area(rects)，每项为 (x1,y1,x2,y2)，返回 u128。
- **思路**　纵坐标排序时向两个事件写入相反的端点顺序，直接区分加减。堆式线段树不补齐，标记整段后沿两条边界回升。
- **推导**　纵轴有 n 个相邻条带，叶子从下标 n 开始。宽度为 h 的这一层中，被区间分解直接选中的 p 恰覆盖 [ph−n,(p+1)h−n)。未补齐树中跨越末首的节点不会直接标记，只由儿子合并。坐标先转无符号再相减。
- **测试**　[data_structure_offline](tests/data_structure_offline.cpp) · [data_structure_rectangle_edges](tests/data_structure_rectangle_edges.cpp)

```cpp
inline u128 rectangle_union_area(const vector<array<int, 4>>& rects) {
    vector<array<int, 3>> e;
    vector<pair<int, int>> y;
    e.reserve(2 * rects.size());
    y.reserve(2 * rects.size());
    for (auto [x, a, z, b] : rects) {
        if (x == z || a == b) continue;
        y.emplace_back(min(a, b), e.size());
        y.emplace_back(max(a, b), e.size() + 1);
        e.push_back({min(x, z)});
        e.push_back({max(x, z)});
    }
    if (e.empty()) return 0;
    ranges::sort(y, {}, &pair<int, int>::first);
    // y 排一次。进入事件写低、高，退出事件写高、低。
    int n = -1;
    for (auto [x, i] : y) {
        if (n < 0 || y[n].first != x) y[++n].first = x;
        e[i][1] = e[i ^ 1][2] = n;
    }
    ranges::sort(e, {}, [](auto& u) { return u[0]; });
    vector<pair<int, u64>> t(2 * n);
    auto pull = [&](int p) {
        if (!t[p].first) t[p].second = p < n ? t[2 * p].second + t[2 * p + 1].second : 0;
    };
    u128 ans = 0;
    u64 last = 0;
    for (auto [x, l, r] : e) {
        ans += (u128)(x - last) * t[1].second;
        last = x;
        int d = l < r ? 1 : -1;
        if (d < 0) swap(l, r);
        l += n;
        r += n;
        int h = 1;
        // 只标记完整块。被选中的 p 恰含 h 个连续叶子。
        auto tag = [&](int p) {
            if ((t[p].first += d) != 0)
                t[p].second = (u64)y[(p + 1) * h - n].first - y[p * h - n].first;
            else
                pull(p);
        };
        for (int a = l, b = r; a < b; a /= 2, b /= 2, h *= 2) {
            if (a & 1) tag(a++);
            if (b & 1) tag(--b);
        }
        for (int a = l / 2, b = (r - 1) / 2; b; a /= 2, b /= 2) {
            if (a && a != b) pull(a);
            pull(b);
        }
    }
    return ans;
}

signed main() {
    auto x = rectangle_union_area({{0, 0, 2, 3}});
    char s[40];
    cout.write(s, to_chars(s, s + 40, x).ptr - s);
}
```

<a id="a31"></a>

### 01.31　含唯一值的子数组计数

[`data_structure/unique_subarrays.hpp`](algo/data_structure/unique_subarrays.hpp) · 38 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计至少有一个值恰好出现一次的非空子数组。
- **复杂度**　D 种不同值，时间 O(n log(D+1))，空间 O(n)。
- **限制**　结果在 64 位内，数组可含负值与重复值。
- **接口**　unique_subarrays(a) 返回计数，a[0] 占位。
- **思路**　令 p 为该值的上次位置、q 为上上次位置，缺省为 0。用起点减一表示下标，右端移到 i 时删 [q,p)，加 [p,i)。只维护当前前缀的完整二进制块。
- **推导**　节点 [l,r) 用 l+r 编号，记录直接覆盖次数乘长度加两子并长，取不超过长度的部分即并长。前缀每次只合并刚完整的块，旧块的规范分解不变。高层更新需要该值两次出现之间跨过对应的二进制边界。
- **测试**　[data_structure_offline](tests/data_structure_offline.cpp) · [data_structure_rectangle_edges](tests/data_structure_rectangle_edges.cpp)
- **整题**　[data_structure_unique](examples/data_structure_unique.cpp)

```cpp
inline int unique_subarrays(const vector<int>& a) {
    int n = a.size(), ans = 0, len = 0;
    vector<int> prev(n), t(2 * n);
    map<int, int> last;
    for (int i = 1; i < n; ++i) {
        // 偶数槽是尚未合并的内部节点，先临时存直接命中的末次位置。
        int& v = t[2 * ((u64)a[i] % n)];
        prev[i] = exchange(v && a[v] != a[i] ? last[a[i]] : v, i);
    }
    for (int i = 1; i < n; ++i) {
        int p = prev[i], q = prev[p];
        // 仅维护已到达位置，合并当前刚完整的二进制块。
        for (int w = 1; !(i & w); w *= 2) {
            int k = 2 * (i - w);
            t[k] = min(w, t[k - w]) + min(w, t[k + w]);
        }
        auto add = [&](auto&& self, int l, int r) -> int {
            int k = l + r, w = r - l, old = min(w, t[k]);
            if (q <= l && r <= p)
                t[k] -= w;
            else if (p <= l)
                t[k] += w;
            else {
                int m = k / 2;
                if (q < m) t[k] += self(self, l, m);
                t[k] += self(self, m, r);
            }
            return min(w, t[k]) - old;
        };
        for (int r = i; r > q; r &= r - 1) len += add(add, r & (r - 1), r);
        ans += len;
    }
    return ans;
}

signed main() {
    cout << unique_subarrays({0, 1, 2, 1});
}
```

<a id="a32"></a>

### 01.32　精确线段李超树

[`data_structure/li_chao_segments.hpp`](algo/data_structure/li_chao_segments.hpp) · 116 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按整数横坐标查覆盖线段的最高点或最低点。
- **复杂度**　域宽 W，插段摊还 O(log²(W+1))，查询 O(log(W+1))，m 段空间 O(1+m log(W+1))。
- **限制**　坐标可取有符号 64 位全域。两横端点及查询点须在构造域内，端点可倒置。value 仅对非零编号和段内点调用。
- **接口**　LiChaoSegments(l,r,minimum)，add(x1,y1,x2,y2) 返回 1 起编号，query(x) 返回编号，空为 0。value(id,x) 返回分数。
- **思路**　按距两端的距离加权，分母恒正。交叉乘积分高低位比较，竖线只留最优端点，平局取小编号。
- **推导**　设 B=2^64，分子为 hB+l，0≤l&lt;B。再乘分母 d 的高部为 hd+⌊ld/B⌋，低部为 ld 对 B 的余数。高部带符号，低部无符号，按这个顺序比较。
- **测试**　[data_structure_envelope](tests/data_structure_envelope.cpp) · [data_structure_envelope_edges](tests/data_structure_envelope_edges.cpp)

```cpp
struct RealLine {
    long double k, b;
    long double operator()(int x) const { return k * x + b; }
};
template <class Line = RealLine> struct LiChao {
    struct Node {
        int a, b, id;
    };
    vector<Node> tr{{}};
    vector<Line> f;
    vector<array<int, 2>> range;
    auto bounds(int i) const { return i < ssize(range) ? range[i] : array{lo, hi}; }
    int lo, hi, root = 0;
    bool minimum;
    LiChao(int l, int r, bool minimum = false) : lo(l), hi(r), minimum(minimum) {}
    auto value(int i, int x) const { return f[i - 1](x); }
    bool better(int i, int j, int x) const {
        if (!i || !j) return i > j;
        auto a = value(i, x), b = value(j, x);
        // 同值取小编号。i 编号小时，只问对方能否严格胜出。
        bool tie = i < j;
        return (tie == minimum ? b < a : a < b) != tie;
    }
    int add(Line z) { return add(z, lo, hi); }
    int add(Line z, int l, int r) {
        assert(lo <= l && l <= r && r <= hi);
        f.push_back(z);
        if (l > lo || r < hi) {
            range.resize(f.size(), {lo, hi});
            range.push_back({l, r});
        }
        root = insert(root, lo, hi, f.size());
        return f.size();
    }
    int insert(int p, int l, int r, int i) {
        if (!p) return -i;
        int m = midpoint(l, r);
        if (p < 0) {
            auto [x, y] = bounds(-p);
            tr.push_back(x <= l && r <= y ? Node{0, 0, -p}
                                          : Node{x <= m ? p : 0, y > m ? p : 0, 0});
            p = tr.size() - 1;
        }
        auto& [a, b, j] = tr[p];
        auto [x, y] = bounds(i);
        bool u = x <= m, v = m < y;
        if (x <= l && r <= y) {
            bool left = better(i, j, l);
            // 右边界、右枝未展开或有局部段时，多比右端可免下探。
            if (!j || l == r ||
                ((r == hi || b <= 0 || !range.empty()) && left == better(i, j, r))) {
                if (left) j = i;
                return p;
            }
            bool w = l == m ? left : better(i, j, m);
            if (w) swap(i, j);
            u = left != w;
            v = !u;
        } else if (j && !better(i, j, max(x, l)) && !better(i, j, min(y, r)))
            return p;
        if (u) tr[p].a = insert(a, l, m, i);
        if (v) tr[p].b = insert(tr[p].b, m + 1, r, i);
        return p;
    }
    int query(int x) const {
        int p = root, l = lo, r = hi, ans = 0;
        while (p > 0) {
            auto [a, b, i] = tr[p];
            if (better(i, ans, x)) ans = i;
            int m = midpoint(l, r);
            if (x <= m)
                p = a, r = m;
            else
                p = b, l = m + 1;
        }
        auto [a, b] = bounds(-p);
        return a <= x && x <= b && better(-p, ans, x) ? -p : ans;
    }
};

struct LiChaoSegments {
    struct Fraction {
        i128 num, den;
        bool operator<(Fraction t) const {
            // 128 × 64 的有符号乘积，分成高 128 位与低 64 位。
            auto mul = [](i128 x, u64 d) {
                u128 p = (u128)(u64)x * d;
                return pair{(x >> 64) * d + (i128)(p >> 64), (u64)p};
            };
            return mul(num, t.den) < mul(t.num, den);
        }
    };
    struct Line {
        int l, a, b;
        u64 d;
        Fraction operator()(int x) const {
            i128 k = (i128)x - l;
            return {(d - k) * a + k * b, d};
        }
    };
    LiChao<Line> tree;
    LiChaoSegments(int l, int r, bool minimum = false) : tree(l, r, minimum) {}
    int add(int x, int a, int y, int b) {
        if (x > y) swap(x, y), swap(a, b);
        if (x == y) a = b = tree.minimum ? min(a, b) : max(a, b);
        return tree.add({x, a, b, max(1ULL, (u64)y - x)}, x, y);
    }
    int query(int x) const { return tree.query(x); }
    Fraction value(int id, int x) const { return tree.value(id, x); }
};

signed main() {
    LiChaoSegments t(1, 10);
    t.add(1, 3, 4, 8);
    cout << t.query(2);
}
```

<a id="a33"></a>

### 01.33　动态开点李超树

[`data_structure/li_chao.hpp`](algo/data_structure/li_chao.hpp) · 85 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　维护直线或局部定义函数的最大值、最小值与来源。
- **复杂度**　域宽 W，查询 O(log(W+1))，整线与线段插入摊还 O(log(W+1)) 与 O(log²(W+1))，共 m 条、其中 s 条为局部段，空间 O(1+m+s log(W+1))。
- **限制**　局部段和查询点在构造整数域内。含舍入与平局规则，每对函数在交集上优劣至多交换一次。默认 long double 有舍入误差。
- **接口**　LiChao&lt;&gt;(l,r,minimum) 默认取大。add(line) 或 add(line,l,r) 返回 1 起编号，query(x) 平局取小编号，无覆盖为 0，value(id,x) 只对非零编号及其定义域内的点求值。
- **思路**　负编号延迟拆分单条线段。局部段在交集两端都败即可删。整段在中点留优者，按左端与中点的胜负决定输家去哪一侧。
- **推导**　局部函数只在自身定义域内求值。相同函数值时先插入者优先。若浮点舍入使优劣多次反转，端点剪枝会失效。要精确比较整数端点线段可用 LiChaoSegments。
- **测试**　[data_structure_envelope](tests/data_structure_envelope.cpp)

```cpp
struct RealLine {
    long double k, b;
    long double operator()(int x) const { return k * x + b; }
};
template <class Line = RealLine> struct LiChao {
    struct Node {
        int a, b, id;
    };
    vector<Node> tr{{}};
    vector<Line> f;
    vector<array<int, 2>> range;
    auto bounds(int i) const { return i < ssize(range) ? range[i] : array{lo, hi}; }
    int lo, hi, root = 0;
    bool minimum;
    LiChao(int l, int r, bool minimum = false) : lo(l), hi(r), minimum(minimum) {}
    auto value(int i, int x) const { return f[i - 1](x); }
    bool better(int i, int j, int x) const {
        if (!i || !j) return i > j;
        auto a = value(i, x), b = value(j, x);
        // 同值取小编号。i 编号小时，只问对方能否严格胜出。
        bool tie = i < j;
        return (tie == minimum ? b < a : a < b) != tie;
    }
    int add(Line z) { return add(z, lo, hi); }
    int add(Line z, int l, int r) {
        assert(lo <= l && l <= r && r <= hi);
        f.push_back(z);
        if (l > lo || r < hi) {
            range.resize(f.size(), {lo, hi});
            range.push_back({l, r});
        }
        root = insert(root, lo, hi, f.size());
        return f.size();
    }
    int insert(int p, int l, int r, int i) {
        if (!p) return -i;
        int m = midpoint(l, r);
        if (p < 0) {
            auto [x, y] = bounds(-p);
            tr.push_back(x <= l && r <= y ? Node{0, 0, -p}
                                          : Node{x <= m ? p : 0, y > m ? p : 0, 0});
            p = tr.size() - 1;
        }
        auto& [a, b, j] = tr[p];
        auto [x, y] = bounds(i);
        bool u = x <= m, v = m < y;
        if (x <= l && r <= y) {
            bool left = better(i, j, l);
            // 右边界、右枝未展开或有局部段时，多比右端可免下探。
            if (!j || l == r ||
                ((r == hi || b <= 0 || !range.empty()) && left == better(i, j, r))) {
                if (left) j = i;
                return p;
            }
            bool w = l == m ? left : better(i, j, m);
            if (w) swap(i, j);
            u = left != w;
            v = !u;
        } else if (j && !better(i, j, max(x, l)) && !better(i, j, min(y, r)))
            return p;
        if (u) tr[p].a = insert(a, l, m, i);
        if (v) tr[p].b = insert(tr[p].b, m + 1, r, i);
        return p;
    }
    int query(int x) const {
        int p = root, l = lo, r = hi, ans = 0;
        while (p > 0) {
            auto [a, b, i] = tr[p];
            if (better(i, ans, x)) ans = i;
            int m = midpoint(l, r);
            if (x <= m)
                p = a, r = m;
            else
                p = b, l = m + 1;
        }
        auto [a, b] = bounds(-p);
        return a <= x && x <= b && better(-p, ans, x) ? -p : ans;
    }
};

signed main() {
    LiChao<> t(-5, 5);
    t.add({2, -3});
    cout << t.value(t.query(1), 1);
}
```

<a id="a34"></a>

### 01.34　前缀最大点积

[`data_structure/prefix_dot_product.hpp`](algo/data_structure/prefix_dot_product.hpp) · 64 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　插入平面点后求与给定向量的最大点积。
- **复杂度**　共 q 次，时间 O(q log(q+1))，空间 O(q)。
- **限制**　预读操作。当前方向与已插入各点的点积均在 i128 内。
- **接口**　prefix_dot_product(ops)，每项 (x,y,a,b) 先插入再查询，按序返回 i128 列表。
- **思路**　按纵系数的正负分别维护上下凸壳。沿壳的点积先升后降，用 lower_bound 找峰。水平查询只需横坐标极值。
- **推导**　每条壳按横坐标递增。上壳斜率严格递减，纵系数为正时点积的相邻差除以横坐标差也严格递减。下壳同理。只改纵坐标和后继指针，不改集合键。
- **测试**　[data_structure_envelope](tests/data_structure_envelope.cpp) · [data_structure_envelope_edges](tests/data_structure_envelope_edges.cpp)
- **整题**　[data_structure_dot](examples/data_structure_dot.cpp)

```cpp
// 方向 (a,b) 在 b 非负时取上凸壳最大值，否则取下凸壳最大值。
inline vector<i128> prefix_dot_product(const vector<array<int, 4>>& ops) {
    using Dir = pair<int, int>;
    struct Point {
        int x;
        mutable int y;
        mutable const Point* next = nullptr;
        i128 value(Dir d) const { return (i128)x * d.first + (i128)y * d.second; }
        bool operator<(const Point& p) const { return x < p.x; }
        bool operator<(Dir d) const { return next && value(d) < next->value(d); }
    };
    vector<i128> ans(ops.size());
    int end[2]{}, mn = LLONG_MAX, mx = LLONG_MIN;
    for (int i = 0; i < ssize(ops); ++i) {
        auto [x, y, a, b] = ops[i];
        mn = min(mn, x);
        mx = max(mx, x);
        if (b)
            end[b < 0] = i + 1;
        else
            ans[i] = (i128)a * (a < 0 ? mn : mx);
    }
    for (int sign : {1, -1}) {
        set<Point, less<>> s;
        auto bad = [&](auto p, auto q, auto r) {
            i128 a = sign * ((i128)q->y - p->y), b = sign * ((i128)r->y - q->y);
            if ((a < 0) != (b < 0)) return a < 0;
            return (u128)a * ((u64)r->x - q->x) <= (u128)b * ((u64)q->x - p->x);
        };
        for (int i = 0; i < end[sign < 0]; ++i) {
            auto [x, y, a, b] = ops[i];
            auto q = s.insert(s.end(), Point{x, y});
            if (sign > 0 ? y >= q->y : y <= q->y) {
                q->y = y;
                auto r = next(q);
                if (q != s.begin() && r != s.end() && bad(prev(q), q, r)) {
                    s.erase(q);
                } else {
                    while (q != s.begin()) {
                        auto p = prev(q);
                        if (p == s.begin() || !bad(prev(p), p, q)) {
                            p->next = &*q;
                            break;
                        }
                        s.erase(p);
                    }
                    while (r != s.end() && next(r) != s.end() && bad(q, r, next(r)))
                        r = s.erase(r);
                    q->next = r == s.end() ? nullptr : &*r;
                }
            }
            if (b && (b < 0) == (sign < 0)) {
                Dir d{a, b};
                ans[i] = s.lower_bound(d)->value(d);
            }
        }
    }
    return ans;
}

signed main() {
    auto a = prefix_dot_product({{1, 2, 3, 4}});
    cout << (a[0] == 11);
}
```

<a id="a35"></a>

### 01.35　单侧递归与可见斜率

[`data_structure/visible_slopes.hpp`](algo/data_structure/visible_slopes.hpp) · 49 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　单点修改高度，维护从原点可见的正高度点数。
- **复杂度**　建树和空间 O(n)，修改最坏 O(log²(n+1))，查询 O(1)。
- **限制**　横坐标 1 到 n，高度非负且初始为 0。斜率须严格超过 0 和所有前点的斜率才可见。
- **接口**　VisibleSlopes(n)，set(x,h)，visible()。
- **思路**　右段的首点若能超过门槛，整段可见数都可复用。若左兄弟挡住修改前后的点，祖先不必更新。
- **推导**　[1,0,3,8] 把第三个高度改成 4 后，右半段的最高斜率和可见数都没变，总数却从 2 增至 3。只能根据遮挡关系提前结束。
- **测试**　[data_structure_envelope](tests/data_structure_envelope.cpp) · [data_structure_envelope_edges](tests/data_structure_envelope_edges.cpp)

```cpp
struct VisibleSlopes {
    struct Node {
        int x, c;
    };
    int n;
    vector<int> h;
    vector<Node> t;
    explicit VisibleSlopes(int size)
        : n(bit_ceil((u64)size)), h(n + 2), t(n, {n + 1, 0}) {}
    Node get(int p) const {
        if (p < n) return t[p];
        int x = p - n + 1;
        return {x, h[x] > 0};
    }
    int visible() const { return get(1).c; }
    bool higher(int x, int y) const { return (i128)h[x] * y > (i128)h[y] * x; }
    void set(int x, int y) {
        assert(y >= 0);
        int bound = max(y, exchange(h[x], y));
        for (int p = x + n - 1, w = 1; p > 1; w *= 2) {
            auto [a, c] = get(p & ~1);
            if ((p & 1) && (i128)bound * a <= (i128)h[a] * x) break;
            int i = p | 1;
            auto [b, d] = get(i);
            p /= 2;
            t[p] = {a, c};
            if (!higher(b, a)) continue;
            if (!c || higher(i * w - n + 1, a))
                c += d;
            else {
                ++c;
                while (i < n && t[i].c > 1) {
                    auto u = get(i * 2);
                    if (higher(u.x, a))
                        c += t[i].c - u.c, i *= 2;
                    else
                        i = i * 2 + 1;
                }
            }
            t[p] = {b, c};
        }
    }
};

signed main() {
    VisibleSlopes v(3);
    v.set(2, 5);
    cout << v.visible();
}
```

<a id="a36"></a>

### 01.36　吉司机线段树与历史峰值

[`data_structure/segment_beats.hpp`](algo/data_structure/segment_beats.hpp) · 144 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　区间加、逐项取小或取大、历史最大值及单点被压低次数。
- **复杂度**　建树与空间 O(n)，查询 O(log(n+1))，q 次混合操作总时间 O(n log(n+1)+q log²(n+1))。
- **限制**　实际点值与次数均在有符号 64 位内，净变化可超出，和为 i128。空段只读 sum 与 count。
- **接口**　SegmentBeats(a) 全激活，传 n 则全空。insert 重置值、峰值和次数。add、chmin、chmax，query(l,r) 返回 sum、mx、mn、history、count。cap_count(i) 统计被 chmin 严格压低的次数。
- **思路**　段长至多 16 时另存各点。整段限幅将两组并为同值时下探。记住上次的次大值区分最高组，再用无符号差区分最低和中间组。
- **推导**　最高组为整段同值或旧值 x&gt;old。其余取 d=old−x，用无符号数算。中间组和次大始终等距，最低组与次大距离只减。点值大于历史峰值表示未激活，重插会重置历史和次数。
- **测试**　[data_structure_beats](tests/data_structure_beats.cpp) · [data_structure_beats_edges](tests/data_structure_beats_edges.cpp)
- **整题**　[data_structure_beats](examples/data_structure_beats.cpp)

```cpp
struct SegmentBeats {
    struct Point {
        int x = 0, h = LLONG_MIN, c = 0;
    };
    struct Node {
        i128 sum = 0;
        int mx = LLONG_MIN, mn = LLONG_MAX, history = LLONG_MIN;
        int count = 0, high_count = count, low_count = count;
        int second_max = LLONG_MIN, second_min = LLONG_MAX;
        // old 是上次下传或合并时的次大。三个标记是各组本轮的绝对峰值。
        int old = 0, caps = 0;
        int high = LLONG_MIN, low = LLONG_MIN, mid = LLONG_MIN;
        Point operator()(int x) const {
            if (mx == mn || x > old) return {mx, high, caps};
            // 中间组只平移，与次大的距离固定。最低组可被抬升，距离只减。
            u64 d = u64(old) - x;
            if (d >= u64(second_max) - mn) return {mn, low, 0};
            return {(int)(second_max - d), (int)(mid - d), 0};
        }
    };
    static constexpr int B = 16;
    int n;
    vector<Node> tr;
    vector<Point> leaf;
    // t 可以就是 a，两个极值要最后写。
    static void merge(Node& t, const Node& a, const Node& b) {
        t.history = max(a.history, b.history);
        t.sum = a.sum + b.sum;
        t.count = a.count + b.count;
        int hi = max(a.mx, b.mx);
        int lo = min(a.mn, b.mn);

        t.high_count =
            (a.mx >= b.mx ? a.high_count : 0) + (b.mx >= a.mx ? b.high_count : 0);
        t.low_count = (a.mn <= b.mn ? a.low_count : 0) + (b.mn <= a.mn ? b.low_count : 0);
        t.second_max =
            max(a.mx == hi ? a.second_max : a.mx, b.mx == hi ? b.second_max : b.mx);
        t.second_min =
            min(a.mn == lo ? a.second_min : a.mn, b.mn == lo ? b.second_min : b.mn);

        t.old = t.second_max;
        t.mx = hi;
        t.mn = lo;
    }
    static void apply(Node& t, const auto& f) {
        if (!t.count) return;

        auto move = [&](int& x, int& h, int k) {
            auto [y, z, c] = f(x);
            h = max(h, z);
            t.sum += (i128(y) - exchange(x, y)) * k;
            return c;
        };
        t.caps += move(t.mx, t.high, t.high_count);
        t.history = max(t.history, t.high);
        if (t.high_count == t.count)
            t.mn = t.mx;
        else {
            move(t.mn, t.low, t.low_count);
            move(t.second_max, t.mid, t.count - t.high_count - t.low_count);
            t.second_min = f(t.second_min).x;
        }
    }
    template <char op> Node walk(int l, int r, int v = 0, const int* a = nullptr) {
        Node ans;
        auto change = [&](int x) -> Point {
            int y = op == '+' ? x + v : op == '<' ? min(x, v) : max(x, v);
            return {y, max(x, y), op == '<' && x > v};
        };
        auto go = [&](auto self, int p, int L, int R) -> void {
            auto& t = tr[p];
            if (op != '=' && !t.count) return;
            if ((op == '<' && t.mx <= v) || (op == '>' && t.mn >= v)) return;
            bool cut = op == '<' ? v <= t.second_max : op == '>' && v >= t.second_min;
            if (op != '=' && l <= L && R <= r && l != r && (!cut || t.mx == t.mn)) {
                if (op == '?')
                    merge(ans, ans, t);
                else
                    apply(t, change);
                return;
            }
            if (R - L < B) {
                Node z;
                for (int i = op == '?' ? max(l, L) : L; i <= (op == '?' ? min(r, R) : R);
                     ++i) {
                    auto [x, h, c] = leaf[i];
                    bool hit = l <= i && i <= r;
                    if (op == '=' && hit)
                        x = h = a ? a[i] : v, c = 0;
                    else {
                        // 未激活的点才会超过自己的历史峰值。
                        if (x > h) continue;
                        auto shift = [&](Point s) {
                            x = s.x;
                            h = max(h, s.h);
                            c += s.c;
                        };
                        if (t.high != LLONG_MIN) shift(t(x));
                        if (op != '?' && op != '=' && hit) shift(change(x));
                    }
                    if (op != '?') leaf[i] = {x, h, c};
                    auto& y = op == '?' ? ans : z;
                    merge(y, y, {x, x, x, h, 1});
                    if (op == '?' && l == r) ans.caps = c;
                }
                if (op != '?') t = z;
                return;
            }
            int m = (L + R) / 2;
            auto &x = tr[p * 2], &y = tr[p * 2 + 1];
            if (t.high != LLONG_MIN) {
                apply(x, t);
                apply(y, t);
                t.high = t.low = t.mid = LLONG_MIN;
                // 局部查询下推后不再合并，也必须换成新的基准。
                t.caps = 0;
                t.old = t.second_max;
            }
            if (l <= m) self(self, p * 2, L, m);
            if (m < r) self(self, p * 2 + 1, m + 1, R);
            if (op != '?') merge(t, x, y);
        };
        if (n) go(go, 1, 1, n);
        return ans;
    }
    explicit SegmentBeats(int n)
        : n(n), tr(2 * bit_ceil((u64(n) + B - 1) / B)), leaf(u64(n) + 1) {}
    explicit SegmentBeats(const vector<int>& a)
        : SegmentBeats(max<int>(0, ssize(a) - 1)) {
        walk<'='>(1, n, 0, a.data());
    }
    void insert(int i, int v) { walk<'='>(i, i, v); }
    void add(int l, int r, int v) { walk<'+'>(l, r, v); }
    void chmin(int l, int r, int v) { walk<'<'>(l, r, v); }
    void chmax(int l, int r, int v) { walk<'>'>(l, r, v); }
    Node query(int l, int r) { return walk<'?'>(l, r); }
    int cap_count(int i) { return query(i, i).caps; }
};

signed main() {
    SegmentBeats t({0, 5, 3});
    t.chmin(1, 2, 4);
    cout << t.query(1, 2).history;
}
```

<a id="a37"></a>

### 01.37　三属性卡牌计数

[`data_structure/winning_cards.hpp`](algo/data_structure/winning_cards.hpp) · 52 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计逐张至少胜两项的候选牌数。
- **复杂度**　n 张已知牌，两张待排表共 k≤2n+2 项。时间 O(n+k log(k+1))，空间 O(n)。
- **限制**　候选在 [1,p]×[1,q]×[1,r]，须对每张已知牌至少两项严格较大。p,q,r 非负，乘积在 i128 内，已知牌可重复或越界。
- **接口**　winning_cards(p,q,r,cards) 返回 i128。
- **思路**　交替取两端，三个二维投影各用真实见证过滤。按第二项分列，第一项递减时从左右删列，维护余下面积。
- **推导**　任一二维投影同时落败就不合格。每对只用一张见过的牌剪枝，不能拼接不同牌的单项最大值。固定第一项后，第二、三项都有下界，故第三项的可选数有上界。按第二项递增，原始列高单调不减。
- **测试**　[data_structure_beats](tests/data_structure_beats.cpp) · [data_structure_beats_edges](tests/data_structure_beats_edges.cpp)
- **整题**　[data_structure_cards](examples/data_structure_cards.cpp)

```cpp
// 候选牌在 [1,p] × [1,q] × [1,r]，逐张至少胜两项。
inline i128 winning_cards(int p, int q, int r, const vector<array<int, 3>>& input) {
    if (!p || !q || !r) return 0;
    vector<pair<int, int>> a{{0, r}, {q, r}};
    vector<array<int, 3>> cards;
    a.reserve(input.size() + 2);
    cards.reserve(input.size());
    pair<int, int> best[3]{};
    auto good = [&](int i, int x, int y) {
        auto& [a, b] = best[i];
        if (x <= a && y <= b) return false;
        if ((i128)x * y > (i128)a * b) best[i] = {x, y};
        return true;
    };
    int n = input.size();
    for (int i = 1; i <= n; ++i) {
        auto [x, y, z] = input[i & 1 ? i / 2 : n - i / 2];
        x = clamp(x, 0LL, p);
        y = clamp(y, 0LL, q);
        z = clamp(z, 0LL, r);
        bool xwin = good(0, x, y) | good(1, x, z);
        if (xwin) cards.push_back({x, y, z});
        if (good(2, y, z)) a.emplace_back(y, r - z);
    }
    ranges::sort(a, less{}, &pair<int, int>::first);
    ranges::sort(cards, greater{}, [](auto& c) { return c[0]; });
    int l = 0, h = ssize(a) - 1, cap = r;
    auto area = [&](int i) { return (i128)(a[i].first - a[i - 1].first) * a[i].second; };
    i128 s = 0, ans = 0;
    for (int i = h; i; --i) {
        a[i - 1].second = min(a[i - 1].second, a[i].second);
        s += area(i);
    }
    auto count = [&]() { return s + (i128)(q - a[h].first) * cap; };
    // 抬高第二项下界、压低第三项可选数。每列至多从一端删掉。
    for (auto [x, y, z] : cards) {
        ans += count() * (p - x);
        p = x;
        cap = min(cap, r - z);
        while (l < h && a[l + 1].first <= y) s -= area(++l);
        if (a[l].first < y) {
            if (l < h) s -= (i128)(y - a[l].first) * a[l + 1].second;
            a[l].first = y;
        }
        while (h > l && a[h].second > cap) s -= area(h--);
    }
    return ans + count() * p;
}

signed main() {
    cout << (winning_cards(2, 2, 2, {{1, 1, 1}}) == 4);
}
```

<a id="a38"></a>

### 01.38　区间赋值与历史最大值

[`data_structure/historical_max.hpp`](algo/data_structure/historical_max.hpp) · 63 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　区间加、区间赋值，查询当前及历史最大值。
- **复杂度**　建树时间与空间 O(n)，单次 O(log n)。
- **限制**　初值计入历史。每次操作后的点值须在有符号 64 位内，净增量不必。
- **接口**　HistoricalMax(a)，add(l,r,v)，assign(l,r,v)，maximum(l,r)，historical_max(l,r)。
- **思路**　记录本轮总峰值和首次赋值之后的峰值。第一次赋值以前，子段与整段的最大值之差固定。之后所有点相等。
- **推导**　设父段本轮总峰值为 P，赋值后峰值为 Q，子段原最大值减父段原最大值为 d。子段峰值是 max(P+d,Q)。未赋值时取 Q 为最小整数。
- **测试**　[data_structure_history](tests/data_structure_history.cpp) · [data_structure_history_edges](tests/data_structure_history_edges.cpp)
- **整题**　[data_structure_historical_max](examples/data_structure_historical_max.cpp)

```cpp
struct HistoricalMax {
    // peak 是本轮总峰值，post 是首次赋值后的峰值。
    struct Node {
        int mx, h, peak = LLONG_MIN, post = LLONG_MIN;
        void put(int y, int a, int b) {
            if (post >= mx) b = max(b, a);
            post = max(post, b);
            peak = max({peak, mx, a, b});
            h = max(h, peak);
            mx = y;
        }
    };
    int n;
    vector<Node> tr;
    static void push(Node& t, Node& a, Node& b) {
        if (t.peak == LLONG_MIN) return;
        int old = max(a.mx, b.mx);
        for (auto c : {&a, &b}) {
            u64 d = (u64)c->mx - old;
            c->put(t.post < t.mx ? t.mx + d : t.mx, t.peak + d, t.post);
        }
        t.peak = t.post = LLONG_MIN;
    }
    template <char op> int walk(int l, int r, int v = 0, const int* a = nullptr) {
        int ans = LLONG_MIN;
        auto go = [&](auto self, int p, int x, int y) -> void {
            auto& t = tr[p];
            if (l <= x && y <= r && (op != 'B' || x == y)) {
                if (op == 'B')
                    t = {a[x], a[x]};
                else if (op == 'C')
                    t.put(v, LLONG_MIN, v);
                else if (op == '+')
                    t.put(t.mx + v, t.mx + v, LLONG_MIN);
                else
                    ans = max(ans, op == 'H' ? t.h : t.mx);
                return;
            }
            int m = (x + y) / 2, q = p + 2 * (m - x + 1);
            auto &u = tr[p + 1], &w = tr[q];
            if (op != 'B') push(t, u, w);
            if (l <= m) self(self, p + 1, x, m);
            if (m < r) self(self, q, m + 1, y);
            if (op != 'H' && op != 'M') t = {max(u.mx, w.mx), max(u.h, w.h)};
        };
        if (n) go(go, 1, 1, n);
        return ans;
    }
    explicit HistoricalMax(const vector<int>& a)
        : n(max<int>(0, ssize(a) - 1)), tr(2 * n) {
        walk<'B'>(1, n, 0, a.data());
    }
    void add(int l, int r, int v) { walk<'+'>(l, r, v); }
    void assign(int l, int r, int v) { walk<'C'>(l, r, v); }
    int maximum(int l, int r) { return walk<'M'>(l, r); }
    int historical_max(int l, int r) { return walk<'H'>(l, r); }
};

signed main() {
    HistoricalMax t({0, 4, 2});
    t.assign(1, 2, -1);
    cout << t.historical_max(1, 2);
}
```

<a id="a39"></a>

### 01.39　区间采样与历史和

[`data_structure/historical_sum.hpp`](algo/data_structure/historical_sum.hpp) · 79 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　区间加，按指定次数采样当前值并累加历史和。
- **复杂度**　初始化时间与空间 O(n)。整段操作 O(1)，其他操作 O(log(n+1))。
- **限制**　初始全零，采样次数非负。两项查询结果须在 i128 内，内部按 2 的 128 次方取模。
- **接口**　HistoricalSum(n)，add(l,r,v)，sample(l,r,times)，query(l,r) 返回当前和与历史和。
- **思路**　复制末点使总长为三的幂，查询到末点时扣除虚叶合计。等分三段，只存后两段相对均值的偏差和整段采样次数。整段加不动偏差。
- **推导**　三段偏差和为零。3 是奇数，可在 u128 内乘逆元求平均。若祖先已有 t 次采样，局部加 v 时每点历史先减 vt，抵消回溯时的追记。
- **测试**　[data_structure_history](tests/data_structure_history.cpp) · [data_structure_history_edges](tests/data_structure_history_edges.cpp)

```cpp
struct HistoricalSum {
    struct Data {
        u128 s, h;
    };
    struct Node {
        // 后两段相对三段平均值的偏差。第一段偏差为两者之和的相反数。
        Data d[2];
        u128 t;
    };
    Data total{}, pad{};
    int n, m = 1;
    vector<Node> tr;
    explicit HistoricalSum(int n) : n(n), tr(n / 2 + bit_width(u64(n))) {
        while (m < n) m *= 3;
    }
    template <char op> pair<i128, i128> walk(int l, int r, u128 v = 0) {
        // 虚叶跟着第 n 点一起改，查询时一次扣除。
        if (r == n) {
            r = m;
            if (op == '+') pad.s += v * (m - n);
            if (op == 'S') pad.h += v * pad.s;
        }
        // 查询返回所取的和，修改返回增量。t 为祖先累计的采样次数。
        auto visit = [&](auto& dfs, int p, int x, int k, Data z, u128 t) -> Data {
            if (x > r || x + k <= l) return {};
            if (l <= x && x + k - 1 <= r) {
                if (op == '+') return {v * k, -v * k * t};
                if (op == 'S') {
                    if (k > 1 && x <= n) tr[p].t += v;
                    return {0, v * z.s};
                }
                return z;
            }
            return dfs(dfs, p, x, k, {op == '+' ? 0 : z.s, op == '?' ? z.h : 0},
                       op == '+' ? t : 0);
        };
        auto go = [&](auto& self, int p, int x, int k, Data z, u128 t) -> Data {
            auto& [w, q] = tr[p];
            auto& [d, e] = w;
            constexpr u128 inv = u128(-1) / 3 * 2 + 1;
            // 扣掉本层采样，再把两项总和各除以 3。
            z.h = (z.h - z.s * q) * inv;
            z.s *= inv;

            k /= 3;
            t += q;
            auto part = [&](Data b) {
                return visit(self, p + 1, x, k, {z.s + b.s, z.h + b.h}, t);
            };
            Data ans = part({-d.s - e.s, -d.h - e.h});
            for (auto& b : w) {
                x += k;
                p += k / 2;
                Data f = part(b);
                if (op != '?') b.s += f.s, b.h += f.h;
                ans.s += f.s;
                ans.h += f.h;
            }
            if (op != '?')
                for (auto& b : w) b.s -= ans.s * inv, b.h -= ans.h * inv;
            ans.h += q * ans.s;
            return ans;
        };
        auto [s, h] = visit(go, 0, 1, m, total, 0);
        if (op != '?') total.s += s, total.h += h;
        if (op == '?' && r == m) s -= pad.s, h -= pad.h;
        return {s, h};
    }
    void add(int l, int r, int v) { walk<'+'>(l, r, v); }
    void sample(int l, int r, int times = 1) { walk<'S'>(l, r, times); }
    pair<i128, i128> query(int l, int r) { return walk<'?'>(l, r); }
};

signed main() {
    HistoricalSum t(3);
    t.add(1, 3, 2);
    t.sample(1, 3);
    cout << (t.query(1, 2).second == 4);
}
```

<a id="a40"></a>

### 01.40　最短覆盖后缀左端点之和

[`data_structure/suffix_cover_sums.hpp`](algo/data_structure/suffix_cover_sums.hpp) · 82 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　对给定起点和终点范围，求各 [i,j] 中含该段全部不同值的最短后缀左端点之和。
- **复杂度**　离线时间 O((n+q) log(n+1))，空间 O(n+q)。
- **限制**　起点、终点范围均在 [1,n] 内。起点大于终点的项贡献 0，答案在 i128 内。
- **接口**　suffix_cover_sums(a,queries)，每项 (l,r,x,y) 表示 i∈[l,r]、j∈[x,y]，按序返回 i128 列表。
- **思路**　末次出现位置组成递增链。删除一个旧位置只令相邻的一段左端点增加相同的值。将二维前缀的四项系数放入树状数组。
- **推导**　在第 j 列，g(i,j) 等于不小于 i 的第一个末次出现位置。删除位置 o，设它的前驱、后继是 p、k，仅下标 p+1 到 o 的答案增加 k−o。
- **测试**　[data_structure_history](tests/data_structure_history.cpp) · [data_structure_history_edges](tests/data_structure_history_edges.cpp)
- **整题**　[data_structure_suffix_cover](examples/data_structure_suffix_cover.cpp)

```cpp
// g(i,j) 为覆盖 [i,j] 内各值的最短后缀左端，i>j 时为零。
// 每问 (l,r,x,y) 求 i 在 [l,r]、j 在 [x,y] 内的 g 之和。
inline vector<i128> suffix_cover_sums(const vector<int>& a,
                                      const vector<array<int, 4>>& qs) {
    int n = max<int>(0, ssize(a) - 1), q = qs.size();
    if (!q) return {};
    vector<int> pre(n + 1), next(n + 1), link(2 * q);
    auto [lo, hi] = minmax_element(a.begin() + 1, a.end());
    if ((u64)*hi - *lo <= (u64)n) {
        for (int i = 1; i <= n; ++i) pre[i] = exchange(next[a[i] - *lo], i);
    } else {
        iota(next.begin() + 1, next.end(), 1LL);
        sort(next.begin() + 1, next.end(),
             [&](int i, int j) { return pair{a[i], i} < pair{a[j], j}; });
        for (int i = 2; i <= n; ++i) {
            int u = next[i - 1], v = next[i];
            if (a[u] == a[v]) pre[v] = u;
        }
    }
    // 未到的下标以 next 存事件表头，下一步才改成链表后继。
    fill(next.begin(), next.end(), -1);
    for (int i = 0; i < 2 * q; ++i) {
        auto [l, r, x, y] = qs[i / 2];
        link[i] = exchange(next[i & 1 ? x - 1 : y], i);
    }
    vector<i128> ans(q);
    auto solve = [&](auto zero) {
        using T = decltype(zero);
        vector<array<T, 4>> bit(n + 1);
        T change = 0, total = 0;

        for (int j = 1; j <= n; ++j) {
            // 维护末次出现位置链。删去 o 时，[p+1,o] 全部增加 k-o。
            int o = exchange(pre[j], j - 1);
            next[j - 1] = j;
            if (o) {
                int p = pre[o], k = next[o];
                change += (T)(o - p) * (k - o);
                next[p] = k;
                pre[k] = p;
                for (int x : {p, o}) {
                    T d = x == p ? k - o : o - k;
                    for (int i = x + 1; i <= n; i += i & -i) {
                        auto& [a, b, c, e] = bit[i];
                        a += d;
                        b += d * x;
                        c += d * (j - 1);
                        e += d * x * (j - 1);
                    }
                }
            }
            total += change;
            auto sum = [&](int r) {
                // 先精确除 2，模 2 的偶数次幂时 (2^k-1)/3*2+1 是 3 的逆元。
                T w = min(r, j), inv = T(-1) / 3 * 2 + 1;
                T z = w * (w + 1) / 2 * (3 * j + 2 - 2 * w) * inv;
                if (r >= j) return z + total;
                if (!change) return z;
                for (int i = r; i; i -= i & -i) {
                    auto [a, b, c, e] = bit[i];
                    z += (a * r - b) * j - c * r + e;
                }
                return z;
            };
            for (int e = next[j]; e >= 0; e = link[e]) {
                auto [l, r, x, y] = qs[e / 2];
                ans[e / 2] += (e & 1 ? -1 : 1) * (u128)(sum(r) - sum(l - 1));
            }
        }
    };
    // 每列至多 j²，前 n 项之和在 u64 内的最大 n。
    if (n <= 3810777)
        solve(u64{});
    else
        solve(u128{});
    return ans;
}

signed main() {
    auto a = suffix_cover_sums({0, 1, 1}, {{1, 2, 1, 2}});
    cout << (a[0] == 5);
}
```

<a id="a41"></a>

### 01.41　Splay 区间翻转

[`data_structure/splay_sequence.hpp`](algo/data_structure/splay_sequence.hpp) · 92 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　维护序列，支持区间翻转与按位置取值。
- **复杂度**　建树和导出各 O(n)，翻转和访问均摊 O(log(n+1))，空间 O(n)。
- **限制**　初始数组下标 1 起，允许空序列和重复值。含两哨兵的点数不超过 INT32_MAX。
- **接口**　SplaySequence(a)，reverse(l,r)，at(i)，values()。
- **思路**　按 lowbit 线性建树。自顶向下伸展，按目标相对秩直接算出挂到两侧时的最终大小。输出数组末端兼作栈。
- **推导**　左右哨兵也参与排名。先把排名 l 的前驱转到根，再把右子树中排名 r−l+2 的后继转到子树根。中间恰为目标段。向右走时，挂到左树的当前点最终只含本段前 k−1 项。
- **测试**　[data_structure_balanced](tests/data_structure_balanced.cpp) · [data_structure_splay_edges](tests/data_structure_splay_edges.cpp)
- **整题**　[data_structure_reverse](examples/data_structure_reverse.cpp)

```cpp
struct SplaySequence {
    struct Node {
        int32_t c[2], size;
        bool rev;
        int value;
    };
    vector<Node> tr;
    int root;
    explicit SplaySequence(const vector<int>& a) : tr(max<int>(3, ssize(a) + 2)) {
        if (tr.size() > INT32_MAX + 1ULL) throw length_error("SplaySequence");
        int n = tr.size() - 1;
        // 中序第 i 点覆盖半径 lowbit(i)-1，末尾不完整时连左侧父亲。
        for (int i = 1; i <= n; ++i) {
            int k = i & -i;
            int p = (i & (2 * k)) || i + k > n ? i - k : i + k;
            tr[p].c[p < i] = i;
            tr[i].size = min(2 * k - 1, n - i + k);
            if (i > 1 && i < n) tr[i].value = a[i - 1];
        }
        root = tr[0].c[1];
    }
    int push(int p) {
        auto& t = tr[p];
        if (t.rev) {
            t.rev = false;
            swap(t.c[0], t.c[1]);
            for (int x : t.c) tr[x].rev ^= 1;
        }
        return tr[t.c[0]].size + 1;
    }
    int splay(int x, int k) {
        int rank = push(x), n = tr[x].size, tail[2]{};
        while (rank != k) {
            int d = k > rank, y = tr[x].c[d], b = push(y) + d * rank;
            if (d ? k > b : k < b) {
                tr[x].c[d] = tr[y].c[!d];
                tr[y].c[!d] = x;
                tr[y].size = exchange(tr[x].size, d ? b - 1 : tr[x].size - b);
                x = y;
                rank = b;
            }
            // 当前根挂到相反一侧，最终子树只含本段中在目标之前或之后的元素。
            tr[tail[d]].c[d] = x;
            tail[d] = x;
            tr[x].size = d ? k - 1 : tr[x].size - k;
            if (d) k -= rank;
            x = tr[x].c[d];
            rank = x == y ? b - d * rank : push(x);
        }
        for (int d : {0, 1}) {
            tr[tail[d]].c[d] = tr[x].c[!d];
            tr[x].c[!d] = tr[0].c[d];
        }
        tr[x].size = n;
        return x;
    }
    void reverse(int l, int r) {
        assert(1 <= l && l <= r && r + 2 < ssize(tr));
        root = splay(root, l);
        auto& y = tr[root].c[1];
        y = splay(y, r - l + 2);
        tr[tr[y].c[0]].rev ^= 1;
    }
    int at(int i) {
        assert(1 <= i && i + 2 < ssize(tr));
        root = splay(root, i + 1);
        return tr[root].value;
    }
    vector<int> values() {
        int p = root, n = ssize(tr) - 1, k = n;
        vector<int> a(n);
        // 输出从前写，待访问的点从后压栈。
        for (int i = 0; i < n; ++i) {
            while (p) {
                push(p);
                a[--k] = p;
                p = tr[p].c[0];
            }
            p = a[k++];
            a[i] = tr[p].value;
            p = tr[p].c[1];
        }
        a.pop_back();
        return a;
    }
};

signed main() {
    SplaySequence t({0, 2, 1});
    t.reverse(1, 2);
    cout << t.at(1);
}
```

<a id="a42"></a>

### 01.42　按值分裂的 FHQ Treap

[`data_structure/ordered_treap.hpp`](algo/data_structure/ordered_treap.hpp) · 156 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　有序多重集合及对不小于 c 的数批量减 c。
- **复杂度**　普通操作期望均摊 O(log(n+1))，q 次批减总期望 O((q+n log(V+2)) log(n+1))，导出与空间 O(n)。
- **限制**　n 是累计插入数，V 是最大非负值，c≥0。操作与随机优先级独立。最坏树高 n，按较小片递归，栈深 O(log(n+1))。前驱后继严格。
- **接口**　OrderedTreap t，insert 返回编号，erase 删同值最早编号，rank 从 1 起，kth、predecessor、successor 越界为空。subtract_ge(c)，subtraction_counts() 按插入序给次数，删除项为 −1。
- **思路**　正负分树，非负树存余额上下界。次数和值拼成双字，各点记与父亲的差。只合并减前小于 c 和落在 [c,2c) 的两段，再顺接更大的一侧。
- **推导**　高 64 位存次数，低 64 位存值。只给当前值至少 c 的非负数加 2⁶⁴−c，不会从次数借位。拆子树时加回父值，接回时减去。只有落入 [c,2c) 的点可能跨过原左段，且新值严格小于原值一半，故每个点仅交错 O(log(V+2)) 次。
- **测试**　[data_structure_balanced](tests/data_structure_balanced.cpp) · [data_structure_purchase](tests/data_structure_purchase.cpp) · [data_structure_splay_edges](tests/data_structure_splay_edges.cpp)

```cpp
struct OrderedTreap {
    // 高字为次数，低字为值。只存与父亲的差。减法不会让非负值变为负数。
    struct Node {
        int c[2], size;
        u64 priority;
        u128 value;
    };
    vector<Node> tr{{}};
    int root = 0, neg = 0, hi = -1, lo = LLONG_MAX;
    mt19937_64 rng;
    explicit OrderedTreap(
        u64 seed = chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {}
    int size() const { return tr[root].size + tr[neg].size; }
    int cut(int x, int d) {
        int p = tr[x].c[d];
        tr[p].value += tr[x].value;
        return p;
    }
    array<int, 2> split(int p, int x, int id = 0) {
        // 下行借 size 记来路，向右走时取反。回溯时恢复大小。
        int s = 0;
        while (p) {
            int d = pair{(int)tr[p].value, p} < pair{x, id};
            tr[p].size = d ? ~s : s;
            s = exchange(p, cut(p, d));
        }
        array<int, 2> z{};
        while (s) {
            auto& t = tr[s];
            int prev = t.size, d = prev < 0;
            if (id < 0 && (int)t.value == x)
                id = 0, z[1] = cut(s, 1);
            else {
                tr[t.c[d] = z[!d]].value -= t.value;
                t.size = 1 + tr[t.c[0]].size + tr[t.c[1]].size;
                z[!d] = s;
            }
            s = d ? ~prev : prev;
        }
        return z;
    }
    int unite(int a, int b, bool ordered = false) {
        // 只递归合并较小的另一半，长边界沿 link 接下去。
        int out, *link = &out;
        u128 base = 0;
        while (a && b) {
            if (tr[a].priority < tr[b].priority) swap(a, b);
            auto& t = tr[*link = a];
            t.size += tr[b].size;
            int d;
            if (ordered || tr[b].size == 1)
                d = pair{(int)t.value, a} < pair{(int)tr[b].value, b};
            else {
                auto z = split(b, (int)t.value, a);
                d = tr[z[0]].size < tr[z[1]].size;
                if (z[!d]) {
                    t.c[!d] = unite(cut(a, !d), z[!d]);
                    tr[t.c[!d]].value -= t.value;
                }
                b = z[d];
            }
            link = &t.c[d];
            a = cut(a, d);
            base = exchange(t.value, t.value - base);
        }
        tr[*link = a | b].value -= base;
        return out;
    }
    int insert(int x) {
        hi = max(hi, x);
        if (x >= 0) lo = min(lo, x);
        int p = tr.size();
        tr.push_back({{}, 1, rng(), (u64)x});
        int& r = x < 0 ? neg : root;
        r = unite(r, p);
        return p;
    }
    // 按 (值,编号) 比较，固定删除最早插入的同值项。
    bool erase(int x) {
        int& r = x < 0 ? neg : root;
        int n = tr[r].size;
        auto [a, b] = split(r, x, -1);
        r = unite(a, b, true);
        return tr[r].size != n;
    }
    // K 按秩，P 找严格前驱并累计小于 x 的个数，S 找严格后继。
    template <char op> pair<int, optional<int>> walk(int x) const {
        int m = tr[neg].size;
        bool left = op == 'K' ? x <= m : x < 0;
        int k = left ? 1 : m + 1;
        optional<int> ans;
        u64 v = 0;
        for (int p = left ? neg : root; p;) {
            auto& t = tr[p];
            v += t.value;
            int r = k + tr[t.c[0]].size;
            if (op == 'K' && r == x) return {r, (int)v};
            int d = op == 'K' ? r < x : op == 'P' ? (int)v < x : (int)v <= x;
            if (op != 'K' && d == (op == 'P')) ans = v;
            if (d) k = r + 1;
            p = t.c[d];
        }
        if (op != 'K' && !ans && left == (op == 'S')) ans = kth(m + (op == 'S'));
        return {k, ans};
    }
    int rank(int x) const { return walk<'P'>(x).first; }
    optional<int> kth(int k) const { return walk<'K'>(k).second; }
    optional<int> predecessor(int x) const { return walk<'P'>(x).second; }
    optional<int> successor(int x) const { return walk<'S'>(x).second; }
    void subtract_ge(int c) {
        assert(c >= 0);
        if (c > hi) return;
        hi -= c;
        u128 step = (u128{1} << 64) - c;
        if (c <= lo) {
            lo -= c;
            tr[root].value += step;
            return;
        }
        lo = 0;
        hi = max(hi, c - 1);
        auto [a, b] = split(root, c);
        tr[b].value += step;
        if (hi < c) {
            root = unite(a, b);
            return;
        }
        auto [u, v] = split(b, c);
        root = unite(unite(a, u), v, true);
    }
    vector<int> subtraction_counts() const {
        vector<int> ans(tr.size(), -1);
        // ans 暂存回程父亲，左右都访问过时换成次数。
        ans[0] = 0;
        for (int start : {root, neg}) {
            int prev = 0, p = start;
            u128 v = 0;
            while (p) {
                auto& t = tr[p];
                if (ans[p] < 0) ans[p] = prev, v += t.value;
                int q = t.c[ans[t.c[0]] >= 0];
                if (ans[q] >= 0) q = exchange(ans[p], v >> 64), v -= t.value;
                prev = exchange(p, q);
            }
        }
        return ans;
    }
};

signed main() {
    OrderedTreap t;
    t.insert(8);
    t.subtract_ge(3);
    cout << *t.kth(1);
}
```

<a id="a43"></a>

### 01.43　按顺序批量扣费

[`data_structure/purchase_counts.hpp`](algo/data_structure/purchase_counts.hpp) · 54 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　已知 n 个余额和 m 笔费用。买得起就扣，逐人求总次数。
- **复杂度**　V 为最大非负初值。时间 O((m+n log(m+2)) log(V+2))，空间 O(n+m)。
- **限制**　余额、费用从 1 起。费用非负，零价也计次，初始负数一次也不付。
- **接口**　purchases(a,c) 按值接收两个数组，返回与 a 同长的计数。原表不用时可传 move(a) 和 move(c)。
- **思路**　先数零价。每轮以最大余额的一半分大小价。逆扫维护第一笔可付的大价或付不起的小价。下一轮只剩小价，最大余额至少减半。
- **推导**　逆扫时 s 为已遇小价总和的相反数，q 为个数。余额 A 在断点表中取 t≤s+A 的最后一项，新余额 s+A−t，剩余 r 笔小价以后再看。本轮付了 q−r 笔小价，另按 k 的符号加一笔大价。
- **测试**　[data_structure_purchase](tests/data_structure_purchase.cpp)
- **整题**　[data_structure_subtract](examples/data_structure_subtract.cpp)

```cpp
vector<int> purchases(vector<int> a, vector<int> c) {
    int n = ssize(a);
    vector<int> link(n), ans(n);
    if (c.empty()) return ans;
    ranges::reverse(c);
    c.pop_back();
    int zero = erase(c, 0), m = ssize(c), top = 0;
    vector<int> head(m + 1);
    for (int i = 1; i < n; ++i)
        if (a[i] >= 0)
            ans[i] = zero, top = max(top, a[i]), link[i] = exchange(head[m], i);
    // 金额不超过 hi。大于 b 的费用至多付一次。
    while (top) {
        int hi = exchange(top, 0), b = hi / 2, q = 0;
        i128 s = 0;
        // 断点 (t,k) 从小到大。k=-r 表示停在小价，k=r+1 表示付了一笔大价。
        deque<pair<i128, int>> v(1);
        for (int j = 1; j <= m; ++j) {
            int x = c[j - 1];
            if (x <= b)
                s -= c[q++] = x, v.emplace_front(s, -q);
            else if (x <= hi) {
                while (v.back().first >= s + x) v.pop_back();
                v.emplace_back(s + x, q + 1);
            }
            // 回挂位置至多 j，先取走本轮链。
            for (int i = exchange(head[j], 0); i;) {
                int r = q;
                if (a[i] > b) {
                    i128 y = s + a[i];
                    auto [t, k] = y >= v.back().first
                                      ? v.back()
                                      : *prev(ranges::upper_bound(v, pair{y, m}));
                    r = k > 0 ? k - 1 : -k;
                    a[i] += s - t;
                    ans[i] += q - r + (k > 0);
                }
                // 直接支付几笔，减少下一轮的二分。
                for (int h = max(0LL, r - 12); r > h && a[i];)
                    if (int x = c[--r]; x <= a[i]) a[i] -= x, ++ans[i];
                if (!a[i]) r = 0;
                if (r) top = max(top, a[i]);
                i = exchange(link[i], exchange(head[r], i));
            }
        }
        m = q;
    }
    return ans;
}

signed main() {
    auto num = purchases({0, 8, 1}, {0, 5, 4, 0, 1});
    assert(num[1] == 3 && num[2] == 2);
}
```

<a id="a44"></a>

### 01.44　隐式 FHQ Treap 与位置加权和

[`data_structure/sequence_treap.hpp`](algo/data_structure/sequence_treap.hpp) · 191 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按排名编辑序列、根据节点编号查位置、翻转与位置幂加权和。
- **复杂度**　设 D=K+1。建树 O(nD²)，插删期望均摊 O(D² log(n+1))，点改和查询期望 O(D log(n+1))。空间 O(ND)。
- **限制**　K 为 0 到 10 的整数，仅 K=0 支持区间加与翻转。累计节点 N≤INT32_MAX，操作独立于优先级。点值用 int，模数非负，为零时所问结果须在 i128 内。地址空间紧时按累计节点数加一预留。
- **接口**　SequenceTreap&lt;K&gt;(a,mod)，insert(pos,v) 返回编号，erase、set、at、maximum，position(id) 已删返回 0。weighted_sum(l,r,k) 权为 (i−l+1)^k，仅此和取模。K=0 另有 add、reverse。
- **思路**　父链当建树栈。修改点的各祖先按局部下标加幂差，无右树时上拉也只追加一个点。懒加量由最大值差还原，翻转后的排名从下向上镜像。
- **推导**　右段各位置平移 d，按二项式展开并用秦九韶法算一阶查询。精确模式用 u128 自然回绕，出口转回 i128。取模时可保留不足 96 位的中间值。最大位置小于 2³¹，最高阶 10 的组合数不超过 252。
- **测试**　[data_structure_balanced](tests/data_structure_balanced.cpp) · [data_structure_sequence_edges](tests/data_structure_sequence_edges.cpp)
- **整题**　[data_structure_powers](examples/data_structure_powers.cpp) · [data_structure_sequence](examples/data_structure_sequence.cpp)

```cpp
// K=0 另支持区间加与翻转。编号按插入先后，删除后位置为零。
template <int K = 0> struct SequenceTreap {
    static_assert(0 <= K && K <= 10);
    struct Node {
        array<int32_t, 2> c{};
        int32_t fa = 0, n = 0;
        int v = 0, mx = LLONG_MIN;
        bool rev = false;
        u64 key;
        array<u128, K + 1> s{};
    };
    vector<Node> tr{{}};
    int root = 0, mod;
    mt19937_64 rng;
    uint8_t C[K + 1][K + 1]{};
    explicit SequenceTreap(
        const vector<int>& a = {}, int mod = 0,
        u64 seed = chrono::steady_clock::now().time_since_epoch().count())
        : mod(mod), rng(seed) {
        assert(mod >= 0);
        for (int i = 0; i <= K; ++i)
            for (int j = 0; j <= i; ++j) C[i][j] = j ? C[i - 1][j - 1] + C[i - 1][j] : 1;
        tr.reserve(a.size() * 2);
        // 父亲链就是当前右脊。弹出时两个孩子均已就绪。
        int p = 0;
        for (int i = 1; i < ssize(a); ++i) {
            make(a[i]);
            while (p && tr[p].key < tr[i].key) {
                tr[i].c[0] = pull(p);
                p = tr[p].fa;
            }
            tr[p].c[1] = i;
            tr[i].fa = p;
            p = i;
        }
        for (; p; p = tr[p].fa) root = pull(p);
    }
    int size() const { return tr[root].n; }
    int make(int v) {
        if (tr.size() > INT32_MAX) throw length_error("SequenceTreap");
        auto& t = tr.emplace_back();
        t.v = v;
        t.key = rng();
        return tr.size() - 1;
    }
    // 右段局部下标 j 变为 d+j。把根并入右段下标 0，以秦九韶法平移。
    u128 shift(int p, int k, int d, u128 v = 0) const {
        auto& s = tr[p].s;
        if (!d && k) return s[k];
        u128 z = s[0] + v;
        if constexpr (K)
            for (int i = 1; i <= k; ++i) z = norm(z) * d + C[k][i] * s[i];
        return z;
    }
    u128 val(i128 x) const { return K && mod && x < 0 ? x % mod + mod : x; }
    // 位置至多 31 位，组合数至多 252。保留不足 96 位的余量仍能安全做下一次乘加。
    u128 norm(u128 x) const { return K && mod && (x >> 96) ? x % mod : x; }
    int pull(int x, int i = 0, u128 v = 0) {
        auto& t = tr[x];
        auto& [l, r] = t.c;
        auto &a = tr[l], &b = tr[r];
        a.fa = b.fa = x;
        t.n = 1LL + a.n + b.n;
        t.mx = max({a.mx, b.mx, t.v});
        // 右树为空时，直接把根当成左树末尾添上的一个点。
        if (!i && !r) i = t.n, v = val(t.v), t.s = a.s;
        if (i)
            for (auto& w : t.s) w = norm(w + v), v = norm(v * i);
        else {
            u128 w = val(t.v);
            for (int k = 0; k <= K; ++k) t.s[k] = norm(a.s[k] + shift(r, k, a.n + 1, w));
        }
        return x;
    }
    void apply(int p, u64 v) {
        if (!p) return;
        auto& t = tr[p];
        int old = t.mx;
        t.mx += v;
        t.s[0] += ((i128)t.mx - old) * t.n;
    }
    void push(int p) {
        if constexpr (!K) {
            auto& t = tr[p];
            auto& [l, r] = t.c;
            // 根值仍在加法前，当前最大值与旧最大值之差即待传量。
            u64 d = (u64)t.mx - max({tr[l].mx, tr[r].mx, t.v});
            if (d) {
                t.v += d;
                apply(l, d);
                apply(r, d);
            }
            if (t.rev) {
                swap(l, r);
                for (int v : t.c) tr[v].rev ^= 1;
                t.rev = false;
            }
        }
    }
    array<int32_t, 2> split(int32_t p, int k) {
        if (!k) return {0, p};
        if (k == tr[p].n) return {p, 0};
        push(p);
        auto& c = tr[p].c;
        int m = tr[c[0]].n + 1, d = k >= m;
        auto a = split(c[d], k - d * m);
        c[d] = exchange(a[!d], p);
        pull(p);
        return a;
    }
    int merge(int a, int b) {
        if (!a || !b) return a | b;
        int d = tr[a].key > tr[b].key, p = d ? a : b;
        push(p);
        auto& v = tr[p].c[d];
        v = d ? merge(v, b) : merge(a, v);
        return pull(p);
    }
    int position(int p) const {
        if (!tr[p].n) return 0;
        int k = tr[tr[p].c[0]].n + 1;
        for (;;) {
            if (tr[p].rev) k = tr[p].n + 1LL - k;
            if (p == root) return k;
            int f = tr[p].fa;
            if (tr[f].c[1] == p) k += tr[tr[f].c[0]].n + 1;
            p = f;
        }
    }
    template <char op> i128 walk(int l, int r, int v = 0) {
        assert(1 <= l && l <= r && r <= size() + (op == 'I'));
        int x = op == 'I' ? make(v) : 0;
        i128 ans = op == 'M' ? LLONG_MIN : x;
        // 右儿子中的 l 可为负，完整子树的位置偏移正好是 1-l。
        auto go = [&](auto&& f, int p, int l, int r) -> int {
            auto& t = tr[p];
            if (op == 'I' && (!p || t.key < tr[x].key)) {
                tr[x].c = split(p, l - 1);
                return pull(x);
            }
            if (l <= 1 && t.n <= r) {
                if (op == 'A') return apply(p, v), p;
                if (op == 'M') return ans = max<i128>(ans, t.mx), p;
                if (op == 'S') return ans = norm(ans + shift(p, v, 1 - l)), p;
            }
            push(p);
            auto& [a, b] = t.c;
            int i = tr[a].n + 1;
            if (l <= i && i <= r) {
                if (op == 'D') return t.n = 0, merge(a, b);
                if (op == 'C') ans = val((i128)v - exchange(t.v, v));
                if (op == 'A') t.v += v;
                if (op == 'M') ans = max<i128>(ans, t.v);
                if (op == 'S') ans = norm(ans + shift(0, v, i - l + 1, val(t.v)));
            }
            if (l < i + (op == 'I')) a = f(f, a, l, r);
            if (i < r) b = f(f, b, l - i, r - i);
            return op == 'M' || op == 'S' ? p : pull(p, op == 'C' ? l : 0, ans);
        };
        root = go(go, root, l, r);
        return op == 'S' && mod ? (ans % mod + mod) % mod : ans;
    }
    int insert(int i, int v) { return walk<'I'>(i, i, v); }
    void erase(int i) { walk<'D'>(i, i); }
    void set(int i, int v) { walk<'C'>(i, i, v); }
    void add(int l, int r, int v)
        requires(K == 0)
    {
        walk<'A'>(l, r, v);
    }
    void reverse(int l, int r)
        requires(K == 0)
    {
        assert(1 <= l && l <= r && r <= size());
        auto [a, b] = split(root, l - 1);
        auto [p, c] = split(b, r - l + 1);
        tr[p].rev ^= 1;
        root = merge(merge(a, p), c);
    }
    int maximum(int l, int r) { return walk<'M'>(l, r); }
    int at(int i) { return maximum(i, i); }
    i128 weighted_sum(int l, int r, int k = 0) {
        assert(0 <= k && k <= K);
        return walk<'S'>(l, r, k);
    }
};

signed main() {
    SequenceTreap<2> t({0, 3, 2}, 10007);
    cout << (t.weighted_sum(1, 2, 2) == 11);
}
```

<a id="a45"></a>

### 01.45　动态森林 Link-Cut Tree

[`data_structure/link_cut_tree.hpp`](algo/data_structure/link_cut_tree.hpp) · 193 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　动态连断边、路径聚合与仿射更新、有根 LCA、子树及边两侧大小。
- **复杂度**　初始化时间与空间 O(n)，单次操作均摊 O(log(n+1))。
- **限制**　n≤INT32_MAX。路径操作、双点断边和边积只要连通就把 x 换成根。失败的连边不换根。非模每步各点真值须在 int 内，正模允许到 LLONG_MAX。
- **接口**　LinkCutTree&lt;&gt;(a,mod)、LinkCutXor、LinkCutMin 共用 query(x,y)、link、cut、set、lca、cut_parent、path_size、subtree_size 和 edge_product。仅和支持 path_affine、path_add。
- **思路**　负父号标虚边。旋转时继承整块，只重算下降点。两次访问就能判断连通。路径不通时查询为空、长度为 0，非法修改返回 false。
- **推导**　实虚边对换不改总大小。旋转只推本轮涉及的层。非模时选根值 v 作基准，S′=(S−nv)m+nv′。若旧值不同，真斜率绝对值小于 2 的 64 次方，若全相等，第一项为零。截距只影响低 64 位的 v′。
- **测试**　[data_structure_lct](tests/data_structure_lct.cpp) · [data_structure_lct_edges](tests/data_structure_lct_edges.cpp)
- **整题**　[data_structure_affine](examples/data_structure_affine.cpp) · [data_structure_edge_product](examples/data_structure_edge_product.cpp) · [data_structure_lct_xor](examples/data_structure_lct_xor.cpp)

```cpp
enum class LinkCutKind { Sum, Xor, Min };
template <LinkCutKind K = LinkCutKind::Sum> struct LinkCutTree {
    static constexpr bool sum = K == LinkCutKind::Sum;
    using A = conditional_t<sum, i128, int>;
    using Tag = conditional_t<sum, u64, bool>;
    struct Node {
        A a = 0;
        Tag m = 1, b = 0;
        bool reversed = false, hi = false;
        // 正父是辅助树边，负父是实链顶端的虚父。
        int32_t c[2]{}, parent = 0, n = 1, all = 1;
        int v = 0;
        // 斜率按低 65 位符号扩展，截距只需低 64 位。
        u128 slope() const { return m - (u128(hi) << 64); }
    };
    vector<Node> tr;
    int mod;
    explicit LinkCutTree(int n, int m = 0) : mod(m) {
        if (n > INT32_MAX) throw length_error("LinkCutTree");
        assert(m >= 0 && (sum || !m));
        tr.resize(n + 1);
        tr[0].n = tr[0].all = 0;
        if constexpr (K == LinkCutKind::Min) tr[0].a = LLONG_MAX;
    }
    explicit LinkCutTree(const vector<int>& a, int m = 0)
        : LinkCutTree(max(0LL, ssize(a) - 1LL), m) {
        for (int i = 1; i < ssize(a); ++i) tr[i].a = tr[i].v = input(a[i]);
    }
    void pull(int x) {
        auto &t = tr[x], &l = tr[t.c[0]], &r = tr[t.c[1]];
        t.n = l.n + 1 + r.n;
        t.a = sum                     ? l.a + t.v + r.a
              : K == LinkCutKind::Min ? min<A>({l.a, t.v, r.a})
                                      : l.a ^ t.v ^ r.a;
    }
    int input(int x) const {
        if (!mod) return x;
        x %= mod;
        return x < 0 ? x + mod : x;
    }
    u128 norm(u128 x) const {
        if (!mod || x < (u64)mod) return x;
        return x >> 64 ? x % mod : (u64)x % mod;
    }
    void apply(int x, u128 m, u128 b) {
        auto& t = tr[x];
        // 非模先减掉 n 个旧基准值，乘斜率后再补 n 个新基准值。
        u128 d = mod ? (t.a > LLONG_MAX ? norm(t.a) : t.a) : t.a - u128(t.n) * t.v;
        t.v = norm(t.v * m + b);
        if (t.n == 1) {
            t.a = t.v;
            return;
        }
        t.a = norm(d * m + u128(t.n) * (mod ? b : u128(t.v)));
        u128 z = norm(t.slope() * m);
        t.m = z, t.hi = z >> 64 & 1;
        t.b = norm(t.b * m + b);
    }
    void push(int x) {
        auto& t = tr[x];
        if (exchange(t.reversed, false)) {
            swap(t.c[0], t.c[1]);
            for (int v : t.c)
                if (v) tr[v].reversed ^= 1;
        }
        if constexpr (sum)
            if (t.m != 1 || t.b || t.hi) {
                for (int v : t.c)
                    if (v) apply(v, t.slope(), t.b);
                t.m = 1, t.hi = false, t.b = 0;
            }
    }
    void rotate(int x) {
        auto& a = tr[x];
        int y = a.parent;
        auto& b = tr[y];
        int z = b.parent, d = b.c[1] == x, w = a.c[!d];
        if (z > 0) tr[z].c[tr[z].c[1] == y] = x;
        a.parent = z, b.parent = x;
        if (w) tr[w].parent = y;
        a.c[!d] = y, b.c[d] = w;
        // x 接管整块，y 失去 x，收回中间的 w。
        a.all = exchange(b.all, b.all - a.all + tr[w].all);
        a.n = b.n, a.a = b.a;
        pull(y);
    }
    Node& splay(int x) {
        auto& a = tr[x];
        if (a.parent <= 0) push(x);
        while (a.parent > 0) {
            int y = a.parent, z = tr[y].parent;
            // 更上层的整块未改变，只推本轮旋转涉及的点。
            if (z > 0) push(z);
            push(y);
            push(x);
            if (z > 0) rotate((tr[y].c[1] == x) == (tr[z].c[1] == y) ? y : x);
            rotate(x);
        }
        return a;
    }
    int access(int x, bool flip = false) {
        int p = 0;
        for (; x; x = -tr[x].parent) {
            auto& t = splay(x);
            int v = exchange(t.c[1], p);
            if (v) tr[v].parent = -x;
            if (p) tr[p].parent = x;
            if (v || p) pull(x);
            p = x;
        }
        tr[p].reversed = flip;
        return p;
    }
    int make_root(int x) { return access(x, true); }
    // q 已含整条路径。不连通时撤销 p 上尚未传播的翻转。
    int expose(int x, int y, bool flip = true) {
        int p = access(x, flip), q = access(y);
        if (p == q || tr[p].parent) return q;
        tr[p].reversed = false;
        return 0;
    }
    int lca(int x, int y) { return expose(x, y, false); }
    bool connected(int x, int y) { return lca(x, y); }
    bool link(int x, int y) {
        int p = access(x), q = access(y);
        if (p == q || tr[p].parent) return false;
        tr[p].reversed = true;
        auto& t = splay(x);
        t.c[0] = q;
        tr[q].parent = x;
        t.all += tr[q].all;
        pull(x);
        return true;
    }
    bool cut_parent(int x) {
        if (access(x) != x) splay(x);
        int u = exchange(tr[x].c[0], 0);
        if (!u) return false;
        tr[u].parent = 0;
        tr[x].all -= tr[u].all;
        pull(x);
        return true;
    }
    bool cut(int x, int y) { return path_size(x, y) == 2 && cut_parent(y); }
    void set(int x, int v) {
        splay(x).v = input(v);
        pull(x);
    }
    int get(int x) { return splay(x).v; }
    optional<A> query(int x, int y) {
        if (int u = expose(x, y)) return norm(tr[u].a);
        return {};
    }
    bool path_affine(int x, int y, int m, int b)
        requires(sum)
    {
        int p = expose(x, y);
        if (p) apply(p, input(m), input(b));
        return p;
    }
    bool path_add(int x, int y, int v)
        requires(sum)
    {
        return path_affine(x, y, 1, v);
    }
    int find_root(int x) {
        x = access(x);
        while (tr[x].c[0]) push(x = tr[x].c[0]);
        splay(x);
        return x;
    }
    int path_size(int x, int y) { return tr[expose(x, y)].n; }
    int component_size(int x) { return tr[access(x)].all; }
    int subtree_size(int x) {
        auto& t = splay(x);
        return t.all - tr[t.c[0]].all;
    }
    optional<int> edge_product(int x, int y) {
        int p = expose(x, y);
        if (tr[p].n != 2) return {};
        int a = tr[p == x ? y : x].all;
        return a * (tr[p].all - a);
    }
};
using LinkCutXor = LinkCutTree<LinkCutKind::Xor>;
using LinkCutMin = LinkCutTree<LinkCutKind::Min>;

signed main() {
    LinkCutTree<> t(3);
    t.link(1, 2);
    t.path_add(1, 2, 4);
    cout << (*t.query(1, 2) == 8);
}
```

<a id="a46"></a>

### 01.46　仅连根与断父边的动态 LCA

[`data_structure/dynamic_lca.hpp`](algo/data_structure/dynamic_lca.hpp) · 59 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　保持有根森林的方向，动态接入一棵树、切下子树并查询最近公共祖先。
- **复杂度**　初始化时间与空间 O(n)，每次操作均摊 O(log(n+1))。
- **限制**　点号为 1 至 n，n≤INT32_MAX。link 的第一个参数必须是根。需要换根、路径统计或任意断边时用 LinkCutTree。
- **接口**　DynamicLca t(n)。link(x,y) 令 x 成为 y 的儿子，cut_parent(x) 断开 x 的父边，失败均返回 false。lca(x,y) 断开时返回 0。
- **思路**　access 后根到 x 在同一实链。再访问 y 时最后接入的点是公共祖先。断父边只需伸展 x，把左子树交给原虚父。
- **推导**　父号还能指向虚父，判辅助根要反查。访问 x 后，若 x 是原树根，就既无父号也无左儿子。接到另一棵树时只需写入虚父。
- **测试**　[data_structure_lct](tests/data_structure_lct.cpp)
- **整题**　[data_structure_lca](examples/data_structure_lca.cpp)

```cpp
struct DynamicLca {
    struct Node {
        int32_t c[2]{}, parent = 0;
    };
    vector<Node> tr;
    explicit DynamicLca(int n) {
        if (n > INT32_MAX) throw length_error("DynamicLca");
        tr.resize(n + 1);
    }
    // 只有父亲也指回 x 时才在同一棵辅助树内。
    int aux(int x) const {
        int y = tr[x].parent;
        return tr[y].c[0] == x || tr[y].c[1] == x ? y : 0;
    }
    void rotate(int x) {
        int y = tr[x].parent, z = tr[y].parent, d = tr[y].c[1] == x, w = tr[x].c[!d];
        if (aux(y)) tr[z].c[tr[z].c[1] == y] = x;
        tr[x].parent = z, tr[y].parent = x;
        tr[x].c[!d] = y, tr[y].c[d] = w;
        if (w) tr[w].parent = y;
    }
    void splay(int x) {
        while (int y = aux(x)) {
            if (int z = aux(y)) rotate((tr[y].c[1] == x) == (tr[z].c[1] == y) ? y : x);
            rotate(x);
        }
    }
    int access(int x) {
        int p = 0;
        for (; x; x = tr[x].parent) {
            splay(x);
            tr[x].c[1] = p;
            p = x;
        }
        return p;
    }
    int lca(int x, int y) {
        int p = access(x), q = access(y);
        return p == q || tr[p].parent ? q : 0;
    }
    bool link(int x, int y) {
        if (lca(x, y) || tr[x].parent || tr[x].c[0]) return false;
        tr[x].parent = y;
        return true;
    }
    bool cut_parent(int x) {
        splay(x);
        int y = exchange(tr[x].c[0], 0), p = exchange(tr[x].parent, 0);
        // 左树是同一实链上的祖先，继承原来的虚父。
        if (y) tr[y].parent = p;
        return y || p;
    }
};

signed main() {
    DynamicLca t(3);
    t.link(2, 1);
    cout << t.lca(1, 2);
}
```

<a id="a47"></a>

### 01.47　动态正向跳跃

[`data_structure/jump_forest.hpp`](algo/data_structure/jump_forest.hpp) · 62 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　修改单点跳距并查询跳出数组的步数。
- **复杂度**　建表 O(n)，含 q 次操作总时间 O((n+q) log(n+1))，空间 O(n)。
- **限制**　n≤INT32_MAX，跳距严格为正，越过右端统一落到出口 0。
- **接口**　JumpForest(power)，set(i,power)，jumps(i)。
- **思路**　实链中序编号递减，每个点只存左树大小加一。换右儿子不改该数。更新时断开左块，整段接入新目标的祖先链。
- **推导**　跳距为正，辅助树中序编号严格递减。实链每一段对答案的贡献是其末点左树大小加一。伸展修改点后，旧左块继承原虚父，新目标一定在被剪下的子树外，访问后直接接成新的左块。
- **测试**　[data_structure_lct_apps](tests/data_structure_lct_apps.cpp) · [data_structure_lct_edges](tests/data_structure_lct_edges.cpp)
- **整题**　[data_structure_jump](examples/data_structure_jump.cpp)

```cpp
struct JumpForest {
    struct Node {
        int32_t c[2]{}, p = 0, rank = 1;
    };
    vector<Node> t;
    int to(int i, int v) const {
        assert(v > 0);
        return v >= ssize(t) - i ? 0 : i + v;
    }
    explicit JumpForest(const vector<int>& a) {
        if (ssize(a) - 1 > INT32_MAX) throw length_error("JumpForest");
        t.resize(a.size());
        for (int i = 1; i < ssize(a); ++i) t[i].p = -to(i, a[i]);
    }
    void rotate(int x) {
        // 实链中序下标递减。rank 只计左树与自身，换右儿子时不变。
        int y = t[x].p, z = t[y].p, d = x < y, b = t[x].c[!d];
        if (z > 0) t[z].c[y < z] = x;
        t[x].p = z;
        t[y].p = x;
        t[b].p = y;
        t[y].c[d] = b;
        t[x].c[!d] = y;
        if (d)
            t[x].rank += t[y].rank;
        else
            t[y].rank -= t[x].rank;
    }
    void splay(int x) {
        while (t[x].p > 0) {
            int y = t[x].p, z = t[y].p;
            if (z > 0) rotate((x < y) == (y < z) ? y : x);
            rotate(x);
        }
    }
    pair<int, int> access(int x) {
        int p = 0, n = 0;
        for (int u = x; u; u = -t[u].p) {
            splay(u);
            n += t[u].rank;
            t[exchange(t[u].c[1], p)].p = -u;
            t[p].p = u;
            p = u;
        }
        return {p, n};
    }
    int jumps(int x) { return access(x).second; }
    void set(int i, int v) {
        splay(i);
        auto& a = t[i];
        t[a.c[0]].p = a.p;
        tie(a.c[0], a.rank) = access(to(i, v));
        ++a.rank;
        t[a.c[0]].p = i;
        a.p = 0;
    }
};

signed main() {
    JumpForest t({0, 1, 2, 1});
    cout << t.jumps(1);
}
```

<a id="a48"></a>

### 01.48　保留最新边的生成森林

[`data_structure/recent_forest.hpp`](algo/data_structure/recent_forest.hpp) · 90 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　流式加入边并返回成环时淘汰的旧边编号。
- **复杂度**　初始化 O(n)，单边均摊 O(log(n+1))，空间 O(n)。
- **限制**　至多 m 条无向边，n≤INT32_MAX，m&lt;INT32_MAX。边号从 1 起，允许重边自环。
- **接口**　RecentForest(n,m)，add(u,v) 返回淘汰编号，无替换为 0，自环返回自身。
- **思路**　边权在实链中序相邻点之间，记在接向父亲的块根。旋转时交换两个块的外边号，非空中间块再交换一次。最小边直接记录所在的孩子。
- **推导**　p 正为辅助树父，负为虚父。low 的绝对值指向块内最早的边，负号表示翻转。伸展时只重算下沉点，目标点接好新儿子再重算。断口两侧分别含原路径的首尾，把首尾用新边接起来。
- **测试**　[data_structure_lct_apps](tests/data_structure_lct_apps.cpp)

```cpp
struct RecentForest {
    // w 是本块与父亲相接的边，low 的绝对值为块内最早间隙所属的孩子号。
    struct Node {
        int32_t c[2]{}, p = 0, low = 0, w = INT32_MAX;
    };
    vector<Node> t;
    int m, time = 0;
    RecentForest(int n, int m) : m(m) {
        if (n > INT32_MAX || m >= INT32_MAX) throw length_error("RecentForest");
        t.resize(n + 1);
    }
    void pull(int x) {
        auto better = [&](int a, int b) { return t[a].w < t[b].w ? a : b; };
        auto pick = [&](int p) { return better(p, abs(t[p].low)); };
        t[x].low = better(pick(t[x].c[0]), pick(t[x].c[1]));
    }
    void push(int x) {
        auto& a = t[x];
        if (a.low >= 0) return;
        a.low = -a.low;
        swap(a.c[0], a.c[1]);
        for (int u : a.c) t[u].low = -t[u].low;
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p, d = t[y].c[1] == x, b = t[x].c[!d];
        if (z > 0) t[z].c[t[z].c[1] == y] = x;
        t[x].p = z;
        t[b].p = t[x].c[!d] = y;
        t[y].p = x;
        t[y].c[d] = b;
        swap(t[y].w, t[x].w);
        if (b) swap(t[y].w, t[b].w);
        pull(y);
    }
    void splay(int x) {
        // 伸展路径只需保留符号。即使原来是单点，也要能接住迟到的翻转。
        t[x].low = t[x].low < 0 ? -1 : 1;
        while (t[x].p > 0) {
            int y = t[x].p, z = t[y].p;
            if (z > 0) push(z);
            push(y);
            push(x);
            if (z > 0) rotate((t[y].c[1] == x) == (t[z].c[1] == y) ? y : x);
            rotate(x);
        }
        push(x);
    }
    int access(int x) {
        int p = 0;
        for (int u = x; u; u = -t[u].p) {
            splay(u);
            int v = exchange(t[u].c[1], p);
            t[v].p = -u;
            t[p].p = u;
            pull(u);
            p = u;
        }
        return p;
    }

    int add(int x, int y) {
        assert(time < m);
        ++time;
        if (x == y) return time;
        int a = access(x);
        t[a].low = -t[a].low;
        int b = access(y), old = 0, d = 0;
        if (a == b || t[a].p) {
            int e = t[b].low;
            old = t[e].w;
            b = t[e].p;
            splay(b);
            d = t[t[b].c[1]].w == old;
            a = exchange(t[b].c[d], 0);
            if (d) y = x;
        }
        splay(y);
        t[y].c[!d] = a;
        t[a].p = y;
        t[a].w = time;
        pull(y);
        return old;
    }
};

signed main() {
    RecentForest f(2, 2);
    f.add(1, 2);
    cout << f.add(2, 1);
}
```

<a id="a49"></a>

### 01.49　边区间连通块数

[`data_structure/range_components.hpp`](algo/data_structure/range_components.hpp) · 157 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在线查询仅保留某段无向边后的连通块个数。
- **复杂度**　预处理 O(n + m log(n+m+1))，查询 O(log(m+1))，空间 O(n + m log(m+1))。
- **限制**　n≤INT32_MAX，m&lt;INT32_MAX，边列表无占位。查询的边编号为从 1 开始的非空闭区间。
- **接口**　RangeComponents(n,edges)，count(l,r)。
- **思路**　第 i 条边在区间中合并两块当且仅当淘汰号小于 l。前 l−1 项一定满足，只查前 r 项。给淘汰号依次发名次，每层按六位稳定分发。
- **推导**　完整高位组有 64h 项，每种数字 h 项。前面有 base 项时，小于 d 的占 d·base/64 项，从全局前缀中减掉即可。最低六位直接用组内位置位图。若没有非自环淘汰号达到 l，区间内每条非自环边都合并两块。
- **测试**　[data_structure_lct_apps](tests/data_structure_lct_apps.cpp) · [data_structure_recent_edges](tests/data_structure_recent_edges.cpp)
- **整题**　[data_structure_range_components](examples/data_structure_range_components.cpp)

```cpp
struct RecentForest {
    // w 是本块与父亲相接的边，low 的绝对值为块内最早间隙所属的孩子号。
    struct Node {
        int32_t c[2]{}, p = 0, low = 0, w = INT32_MAX;
    };
    vector<Node> t;
    int m, time = 0;
    RecentForest(int n, int m) : m(m) {
        if (n > INT32_MAX || m >= INT32_MAX) throw length_error("RecentForest");
        t.resize(n + 1);
    }
    void pull(int x) {
        auto better = [&](int a, int b) { return t[a].w < t[b].w ? a : b; };
        auto pick = [&](int p) { return better(p, abs(t[p].low)); };
        t[x].low = better(pick(t[x].c[0]), pick(t[x].c[1]));
    }
    void push(int x) {
        auto& a = t[x];
        if (a.low >= 0) return;
        a.low = -a.low;
        swap(a.c[0], a.c[1]);
        for (int u : a.c) t[u].low = -t[u].low;
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p, d = t[y].c[1] == x, b = t[x].c[!d];
        if (z > 0) t[z].c[t[z].c[1] == y] = x;
        t[x].p = z;
        t[b].p = t[x].c[!d] = y;
        t[y].p = x;
        t[y].c[d] = b;
        swap(t[y].w, t[x].w);
        if (b) swap(t[y].w, t[b].w);
        pull(y);
    }
    void splay(int x) {
        // 伸展路径只需保留符号。即使原来是单点，也要能接住迟到的翻转。
        t[x].low = t[x].low < 0 ? -1 : 1;
        while (t[x].p > 0) {
            int y = t[x].p, z = t[y].p;
            if (z > 0) push(z);
            push(y);
            push(x);
            if (z > 0) rotate((t[y].c[1] == x) == (t[z].c[1] == y) ? y : x);
            rotate(x);
        }
        push(x);
    }
    int access(int x) {
        int p = 0;
        for (int u = x; u; u = -t[u].p) {
            splay(u);
            int v = exchange(t[u].c[1], p);
            t[v].p = -u;
            t[p].p = u;
            pull(u);
            p = u;
        }
        return p;
    }

    int add(int x, int y) {
        assert(time < m);
        ++time;
        if (x == y) return time;
        int a = access(x);
        t[a].low = -t[a].low;
        int b = access(y), old = 0, d = 0;
        if (a == b || t[a].p) {
            int e = t[b].low;
            old = t[e].w;
            b = t[e].p;
            splay(b);
            d = t[t[b].c[1]].w == old;
            a = exchange(t[b].c[d], 0);
            if (d) y = x;
        }
        splay(y);
        t[y].c[!d] = a;
        t[a].p = y;
        t[a].w = time;
        pull(y);
        return old;
    }
};

struct RangeComponents {
    struct Block {
        u64 mask[65]{};
        int32_t sum[65]{};
    };
    int n, m;
    vector<int32_t> high, loops, last, less;
    vector<vector<Block>> cnt;
    vector<u64> tail;
    RangeComponents(int n, const vector<pair<int, int>>& e)
        : n(n), m(e.size()), high(m + 1), loops(m + 1), last(m + 1), less(m + 1),
          tail(m + 1) {
        vector<int32_t> a(m + 1);
        int i = 0;
        for (RecentForest f(n, m); auto [x, y] : e) {
            int old = f.add(x, y);
            ++less[a[++i] = old];
            last[old] = i;
            high[i] = max<int>(high[i - 1], old < i ? old : 0);
            loops[i] = loops[i - 1] + (x == y);
        }
        if (!high.back()) return;
        for (int j = 1; j <= m; ++j) last[j] = max(last[j], last[j - 1]);
        vector<int32_t> b(m + 1);
        // 倒发名次后 less[l] 恰为整表中淘汰号小于 l 的个数。
        partial_sum(less.begin(), less.end(), less.begin());
        for (int i = 1; i <= m; ++i) a[i] = --less[a[i]];
        cnt.resize(((int)bit_width((u64)m) + 5) / 6);
        // 完整父段每个数字各有 h 项，累计出现次数模 h 就是段内偏移。
        for (int k = ssize(cnt) - 1; k > 0; --k) {
            cnt[k].resize(m / 64 + 1);
            int h = 1LL << (6 * k), pos[64]{}, i = 0;
            for (auto& t : cnt[k]) {
                for (int j = 0; j < 64 && i < m; ++j) {
                    int x = a[++i], d = x >> (6 * k) & 63;
                    t.mask[d + 1] |= 1ULL << j;
                    b[(x & -h) + (pos[d]++ & (h - 1)) + 1] = x;
                }
                int s = 0;
                for (int j = 1; j <= 64; ++j) {
                    t.mask[j] |= t.mask[j - 1];
                    t.sum[j] = s += pos[j - 1];
                }
            }
            a.swap(b);
        }
        for (int i = 1; i <= m; ++i) tail[a[i] + 1] = 1ULL << ((i - 1) % 64);
        for (int i = 1; i <= m; ++i) tail[i] = i % 64 ? tail[i] | tail[i - 1] : 0;
    }
    int count(int l, int r) const {
        int ans = n + l - 1;
        if (l > high[r]) return ans - r + loops[r] - loops[l - 1];
        int x = less[l];
        if (last[l - 1] <= r) return ans - x;
        for (int k = ssize(cnt) - 1; k > 0; --k) {
            int h = 1LL << (6 * k), d = x >> (6 * k) & 63, z = (x >> 6) & -h;
            // 行末前缀减去行内未取的后缀，再扣掉先前父段的贡献。
            auto& t = cnt[k][r / 64];
            auto a = t.mask[d], b = t.mask[d + 1];
            int u = t.sum[d], v = t.sum[d + 1];
            ans -= u - d * z - popcount(a >> (r % 64));
            r = (x & -h) - z + v - u - popcount((a ^ b) >> (r % 64));
        }
        return ans - popcount(tail[x] & (-u64(r > (x & -64)) >> (-r & 63)));
    }
};

signed main() {
    RangeComponents g(3, {{1, 2}, {2, 1}});
    assert(g.count(2, 2) == 2);
    cout << g.count(1, 2);
}
```

<a id="a50"></a>

### 01.50　最小极差生成树

[`data_structure/spanning_width.hpp`](algo/data_structure/spanning_width.hpp) · 94 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求生成树最大与最小边权差的最小值。
- **复杂度**　时间 O(n + m log(m+1) α(n+1))，空间 O(n+m)，递归深度 O(log(m+2))。
- **限制**　无向图，允许负权、重边和自环。n≤1 返回 0，断开返回空。
- **接口**　minimum_spanning_width(n,edges) 按值接收 (u,v,w) 边表，返回可空 i128。
- **思路**　用每点入射权的极值夹住两端，收缩所有窗口都包含的边。固定一端，扫到刚好连通的另一端。更优窗口的两个端点必须一起向左或一起向右。
- **推导**　缩掉必含边后，仍需 k 次合并。根只排剩余边，最窄连续 k 项给出下界。以后在端点候选较多的一侧取四分点。两支的可动端点数之和不增，每支至多保留原来的 7/8。
- **测试**　[data_structure_lct_apps](tests/data_structure_lct_apps.cpp) · [data_structure_recent_edges](tests/data_structure_recent_edges.cpp)
- **整题**　[data_structure_width](examples/data_structure_width.cpp)

```cpp
struct Dsu {
    // 根存负的集合大小，非根存父节点。
    vector<int> p;
    explicit Dsu(int n) : p(n + 1, -1) {}

    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    int size(int x) { return -p[find(x)]; }
    bool same(int u, int v) { return find(u) == find(v); }
    bool unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return false;
        if (p[u] > p[v]) swap(u, v);
        p[u] += p[v];
        p[v] = u;
        return true;
    }
};

inline optional<i128> minimum_spanning_width(int n, vector<array<int, 3>> e) {
    if (n <= 1) return 0;
    if (n > ssize(e) + 1) return {};
    // 每个点都要有非环边入树。窗口左端至多 L，右端至少 R。
    int L = LLONG_MAX, R = LLONG_MIN;
    {
        vector<array<int, 2>> u(n + 1, {LLONG_MIN, LLONG_MAX});
        for (auto [x, y, w] : e)
            if (x != y)
                for (int v : {x, y}) u[v][1] = min(u[v][1], w), u[v][0] = max(u[v][0], w);
        for (int i = 1; i <= n; ++i) L = min(L, u[i][0]), R = max(R, u[i][1]);
    }
    Dsu f(n);
    i128 ans = i128(1) << 64;
    auto clear = [&](auto a) {
        // 根会覆盖原表，但必有至少 n-1 项，整表清空。
        if (ssize(a) + 1 >= n) return void(ranges::fill(f.p, -1));
        for (auto [x, y, w] : a) f.p[x] = f.p[y] = -1;
    };
    auto solve = [&](auto&& self, span<array<int, 3>> g, int l, int r, int k,
                     bool root = false) -> void {
        if (i128(r) - l >= ans || !ans) return;
        while (ssize(g) >= k && i128(r) - g.front()[2] >= ans) g = g.subspan(1);
        while (ssize(g) >= k && i128(g.back()[2]) - l >= ans) g = g.first(g.size() - 1);
        decltype(e) t;
        // 必含的边先缩掉，仍需 k 次合并。只有根独占输入表。
        if (l <= r) {
            for (auto [x, y, w] : g)
                if (l <= w && w <= r && f.unite(x, y) && !--k) break;
            auto v = g;
            int h = 0;
            if (k) {
                if (!root) t.resize(g.size()), v = t;
                for (auto [x, y, w] : g)
                    if ((w < l || w > r) && (x = f.find(x)) != (y = f.find(y)))
                        v[h++] = {x, y, w};
            }
            clear(g);
            if (!k) return void(ans = i128(r) - l);
            g = v.first(h);
        }
        int m = ssize(g);
        if (m < k) return;
        auto key = [](auto& a) { return a[2]; };
        auto cost = [&](int a, int b) { return i128(max(r, g[b][2])) - min(l, g[a][2]); };
        int p = 0, d = 1;
        // 根先试最窄的连续 k 项。往后在可动端点较多的一侧切。
        if (root || k == 1) {
            if (k > 1 && !ranges::is_sorted(g, {}, key)) ranges::sort(g, {}, key);
            i128 best = cost(0, k - 1);
            for (int i = 1; i + k <= m; i++)
                if (auto x = cost(i, i + k - 1); x < best) best = x, p = i;
            if (k == 1) return void(ans = min(ans, best));
        } else {
            d = g[(m - 1) / 2][2] < l;
            p = d ? m / 4 : m - 1 - m / 4;
        }
        int q = p, z = k;
        for (; q >= 0 && q < m; q += d ? 1 : -1)
            if (f.unite(g[q][0], g[q][1]) && !--z) break;
        int a = d ? p : q, b = d ? q : p;
        clear(g);
        if (!z) ans = min(ans, cost(a, b));
        if (root && ans == cost(a, a + k - 1)) return;
        // 从 a 正扫到 b，或从 b 逆扫到 a。失败时 b=m 或 a=-1。
        if (a >= d) self(self, g.first(b), min(l, g[a][2]), r, k);
        if (b < m - !d) self(self, g.subspan(a + 1), l, max(r, g[b][2]), k);
    };
    solve(solve, e, L, R, n - 1, true);
    return ans >> 64 ? nullopt : optional{ans};
}

signed main() {
    cout << (*minimum_spanning_width(3, {{1, 2, 3}, {2, 3, 5}}) == 2);
}
```

<a id="a51"></a>

### 01.51　分块区间加与计数

[`data_structure/range_blocks.hpp`](algo/data_structure/range_blocks.hpp) · 59 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在线区间加，统计严格小于给定值的元素个数。
- **复杂度**　建表 O(n log(n+1))，修改最坏 O(√n)，查询 O(√n log(n+1))，空间 O(n)。
- **限制**　一基闭区间，原值和增量为有符号 64 位。块标记与块内值用 i128。
- **接口**　RangeBlocks(a)，add(l,r,x)，count_less(l,r,x)。
- **思路**　散块中只右移一组。增量为负时整块先加，再补回未选项。右移项按序入队，遇到不动项就先输出更小的队首，写指针不会超过读指针。
- **推导**　把当前块的有序下标分成不动与右移两组。遇到不动项时，以后读到的值即使右移也不会更小，故可先输出队中严格更小的值再输出当前项。其余留在队列。查询整块先看最小与最大值，跨过阈值时才二分。
- **测试**　[data_structure_range_edges](tests/data_structure_range_edges.cpp) · [offline_mo](tests/offline_mo.cpp)

```cpp
struct RangeBlocks {
    int n, b;
    vector<i128> a, tag;
    vector<int> id, t;
    RangeBlocks(const vector<int>& v)
        : n(v.size()), b(sqrt(n) + 1), a(v.begin(), v.end()), tag(n / b + 1), id(n),
          t(b) {
        iota(id.begin(), id.end(), 0LL);
        for (int i = 1; i < n; i += b)
            sort(id.begin() + i, id.begin() + min(n, i + b),
                 [&](int x, int y) { return a[x] < a[y]; });
    }
    void add(int l, int r, int x) {
        for (int i = (l - 1) / b * b + 1, k = i / b; i <= r; i += b, ++k) {
            int j = min(n, i + b);
            if (l <= i && j <= r + 1) {
                tag[k] += x;
                continue;
            }
            // 负移改作给全块打标记，再让未选组右移。
            if (x < 0) tag[k] += x;
            int p = 0, q = 0, u = i;
            for (int h = i; h < j; ++h) {
                int z = id[h];
                if ((l <= z && z <= r) == (x >= 0))
                    a[z] += abs((i128)x), t[q++] = z;
                else {
                    while (p < q && a[t[p]] < a[z]) id[u++] = t[p++];
                    id[u++] = z;
                }
            }
            while (p < q) id[u++] = t[p++];
        }
    }
    int count_less(int l, int r, int x) const {
        int ans = 0;
        for (int i = (l - 1) / b * b + 1, k = i / b; i <= r; i += b, ++k) {
            int j = min(n, i + b);
            i128 y = x - tag[k];
            if (l <= i && j <= r + 1) {
                if (a[id[i]] >= y) continue;
                if (a[id[j - 1]] < y)
                    ans += j - i;
                else
                    ans += partition_point(id.begin() + i, id.begin() + j,
                                           [&](int z) { return a[z] < y; }) -
                           (id.begin() + i);
            } else
                for (int h = max(l, i); h < min(j, r + 1); ++h) ans += a[h] < y;
        }
        return ans;
    }
};

signed main() {
    RangeBlocks a({0, 4, 2, 2});
    a.add(1, 2, 1);
    cout << a.count_less(1, 3, 3);
}
```

<a id="a52"></a>

### 01.52　在线区间众数

[`data_structure/range_mode.hpp`](algo/data_structure/range_mode.hpp) · 58 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　静态数组求区间众数，平局时取最小值。
- **复杂度**　建表 O(n√n)，查询最坏 O(√n)，空间 O(n)。
- **限制**　n≤INT32_MAX，静态非空闭区间。下标和频数用 32 位，原值有符号 64 位。
- **接口**　RangeMode(a)，query(l,r) 返回原值。
- **思路**　稳定排序得到各值出现位置。包含询问的整块区间若保留全部众数位置，直接返回。否则从内部整块的最小众数出发，向内跳次数试两侧。
- **推导**　外层整块的末次位置 j 和次数 z 给出首个位置 p[id[j]−z+1]。只有首末都在询问中才能直接沿用这个判据。否则，能超过内层最小众数的值必在散块出现。从两边各向内试跳，试探成功只会提高频数或改成同频更小值，频数增量之和不超过散块总长。
- **测试**　[data_structure_range_edges](tests/data_structure_range_edges.cpp) · [offline_mo](tests/offline_mo.cpp)

```cpp
struct RangeMode {
    using P = pair<int32_t, int32_t>;
    int b;
    vector<int> value;
    vector<int32_t> a, p, id;
    vector<vector<P>> best;
    RangeMode(const vector<int>& v) : b(sqrt(v.size()) + 1), a(v.size()), id(v.size()) {
        int n = a.size();
        if (n - 1 > INT32_MAX) throw length_error("RangeMode");
        for (int i = 1; i < n; ++i) p.push_back(i);
        stable_sort(p.begin(), p.end(), [&](int i, int j) { return v[i] < v[j]; });
        for (int i = 0; i < ssize(p); ++i) {
            int j = p[i];
            if (value.empty() || value.back() != v[j]) value.push_back(v[j]);
            a[j] = value.size() - 1;
            id[j] = i;
        }
        best.resize(n / b + 1);
        for (int l = 1; l < n; l += b) {
            vector<int32_t> f(value.size());
            int cnt = 0, w = 0, i = l;
            for (int r = l; r < n; r += b) {
                for (; i < min(n, r + b); ++i) {
                    int z = ++f[a[i]];
                    if (z > cnt || (z == cnt && a[i] < a[w])) cnt = z, w = i;
                }
                best[l / b].emplace_back(cnt, w);
            }
        }
    }
    int query(int l, int r) const {
        if (a[l] == a[r] && id[r] - id[l] == r - l) return value[a[l]];
        int s = (l - 1) / b, t = (r - 1) / b;
        // 外层最小众数的首末两次都还在，截去两端后仍取它。
        auto [z, j] = best[s][t - s];
        if (j <= r && p[id[j] - z + 1] >= l) return value[a[j]];
        auto [cnt, w] = s + 1 < t ? best[s + 1][t - s - 2] : P{1, l};
        int ans = a[w];
        // 只在原值更小时允许同频替换。
        auto check = [&](int i, int d) {
            int x = a[i], k = id[i] + d * (cnt - (x < ans));
            while ((u64)k < p.size() && a[p[k]] == x && l <= p[k] && p[k] <= r) {
                cnt += x >= ans;
                ans = x;
                k += d;
            }
        };
        for (int i = l; i <= min(r, (s + 1) * b); ++i) check(i, 1);
        if (s < t)
            for (int i = r; i > t * b; --i) check(i, -1);
        return value[ans];
    }
};

signed main() {
    RangeMode a({0, 4, -2, -2});
    cout << a.query(1, 3);
}
```

<a id="a53"></a>

### 01.53　莫队的两遍分桶

[`data_structure/mo_order.hpp`](algo/data_structure/mo_order.hpp) · 19 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按左块、右端桶组织询问，不做比较排序。
- **复杂度**　普通时间与空间 O(m+1)，回滚模式 O(n+m+1)。
- **限制**　n≥0，key(i) 常数时间返回 [0,n] 内的 pair，i 从 0 起，重复读取须一致。回滚模式要能开 n+1 项。
- **接口**　mo_order(n,m,key,roll) 返回块宽 b、各左块首问 head 和后继 next，−1 表示链尾。roll 默认 false。
- **思路**　先按右端挂链，逆序扫桶，再按左块头插。普通模式奇块反向，m&gt;0 时右桶宽 O(1+n/m)。回滚模式按右端精确升序。
- **推导**　右端桶的宽度普通模式不超过 2n/(m+1)+1。每问因粗化多走两个桶宽，合计 O(n+m)。每个左块内右桶单调，跨块移动另算 O(n√m)。若回滚模式也用粗桶，同一桶里右端倒退会误留元素。
- **测试**　[offline_mo](tests/offline_mo.cpp)

```cpp
inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

signed main() {
    vector<pair<int,int>> q{{1, 4}, {3, 3}};
    auto [b, head, next] = mo_order(4, 2, [&](int i) { return q[i]; });
}
```

<a id="a54"></a>

### 01.54　普通莫队

[`data_structure/mo.hpp`](algo/data_structure/mo.hpp) · 42 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线维护一批闭区间的统计量。
- **复杂度**　m 个询问，回调 O(1) 时，时间 O(m+n√m+1)，含返回值空间 O(m+1)。
- **限制**　1 ≤ l ≤ r ≤ n。可增可删、与操作次序无关，初态为空。普通模式允许稀疏大坐标，包括 LLONG_MAX。
- **接口**　mo(n,q,add,del,get) 返回 vector&lt;int&gt;。增删传位置，get(i) 取 0 起的第 i 问答案。结束时不保证清空。
- **思路**　左右区间不交时直接清空再定位，否则先扩后缩。处理完本次就把后继槽改为答案。
- **推导**　设左端点块长 B。块内左指针总移动量为 O(mB)，右指针在每块扫过 O(n) 个位置。平衡 mB 与 n²/B 得 B 约为 n/√m，另计两遍分桶 O(m+1)。
- **测试**　[offline_mo](tests/offline_mo.cpp)

```cpp
inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline vector<int> mo(int n, const vector<pair<int, int>>& q, auto add, auto del,
                      auto get) {
    auto [b, head, ans] = mo_order(n, ssize(q), [&](int i) { return q[i]; });
    int l = 1, r = 0;
    for (int i : head)
        while (i >= 0) {
            auto [x, y] = q[i];
            if (x > r || y < l) {
                while (l <= r) del(r--);
                l = x;
                r = x - 1;
            }
            while (l > x) add(--l);
            while (r < y) add(++r);
            while (l < x) del(l++);
            while (r > y) del(r--);
            i = exchange(ans[i], get(i));
        }
    return ans;
}

signed main() {
    int sum = 0;
    auto a = mo(
        4, {{2, 4}}, [&](int i) { sum += i; }, [&](int i) { sum -= i; },
        [&](int) { return sum; });
}
```

<a id="a55"></a>

### 01.55　众数出现次数

[`data_structure/mo_frequency.hpp`](algo/data_structure/mo_frequency.hpp) · 68 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求各查询区间内最高出现次数。
- **复杂度**　时间 O(n log(n+1)+m+n√m)，空间 O(n+m)。
- **限制**　a 从 1 起，允许 move。查询列表无占位，区间非空。
- **接口**　mode_frequency(a,q) 按询问顺序返回次数。
- **思路**　把同值位置倒序放进一段。低频值维护倒数第 k 次出现的最右位置，左端越小答案越大。高频值只在询问边界查前缀差。无需莫队排序。
- **推导**　右端固定时 z 只增不减，左端须从大到小处理。某个 k 没改善，后面仍可能改善，如 1,1,2,2,1。若 n≤INT32_MAX，可直接把 solve 体抄出，令 I 为 int32_t。
- **测试**　[offline_mo](tests/offline_mo.cpp)

```cpp
inline vector<int> mode_frequency(vector<int> a, const vector<pair<int, int>>& q) {
    if (q.empty()) return {};
    int n = ssize(a) - 1, m = q.size(), b = 4 * sqrt(m);

    vector<int> ans(m);
    auto solve = [&](auto zero) {
        using I = decltype(zero);
        vector<I> p(n), at(b + 17), cnt(n + 1), l(n + 1, -1), r(n + 1, -1);
        auto [x, y] = ranges::minmax(a | views::drop(1));
        if (u64(y) - x > u64(n)) {
            iota(p.begin(), p.end(), 1LL);
            ranges::sort(p, {}, [&](int i) { return a[i]; });
            int last = 0, c = 0;
            for (int i : p) {
                c += a[i] != last;
                last = exchange(a[i], c);
                ++cnt[c];
            }
        } else
            for (int i = 1; i <= n; ++i) ++cnt[a[i] -= x];
        for (int i = 0; i < m; ++i) ans[i] = exchange(l[q[i].first - 1], i);

        // 左端点递增入右桶，头插后同一右端内左端递减。l 改存各色游标。
        int h = 0;
        for (int i = 0; i <= n; ++i) {
            for (int j = l[i]; j >= 0;) j = exchange(ans[j], exchange(r[q[j].second], j));
            if (l[i] >= 0 && r[i] < 0) r[i] = -2;
            l[i] = h += cnt[i];
            cnt[i] = cnt[i] > b ? -h : h;
        }
        // at[k] 是轻色倒数第 k 次出现位置的最大值。r 的已读部分改存边界。
        h = 1;
        r[0] = 0;
        for (int i = 1; i <= n; ++i) {
            int c = a[i], t = --l[c], z = 1;
            p[t] = i;
            for (int j = 1; j + t < cnt[c]; ++j) at[j + 1] = max(at[j + 1], p[t + j]);
            for (int j = r[i]; j >= 0; j = exchange(ans[j], z)) {
                while (at[z + 16] >= q[j].first) z += 16;
                while (at[z + 1] >= q[j].first) ++z;
            }
            if (r[i] != -1) r[h++] = i;
        }
        // 重色的段尾取负。a[t] 暂存大于 t 的出现数加上段首。
        for (int c = 0; c <= n; ++c)
            if (cnt[c] < 0) {
                int i = l[c];
                for (int j = h; j;) {
                    int t = r[--j];
                    while (i < -cnt[c] && p[i] > t) ++i;
                    a[t] = i;
                }
                for (int j = 0; j < m; ++j) {
                    auto [x, y] = q[j];
                    ans[j] = max(ans[j], a[x - 1] - a[y]);
                }
            }
    };
    if (max(n, m) <= INT32_MAX)
        solve(int32_t{});
    else
        solve(0LL);
    return ans;
}

signed main() {
    cout << mode_frequency({0, 5, 5, 3}, {{1, 3}})[0];
}
```

<a id="a56"></a>

### 01.56　带修改莫队

[`data_structure/mo_updates.hpp`](algo/data_structure/mo_updates.hpp) · 52 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　支持单点赋值和离线区间统计，回调按值维护当前多重集合。
- **复杂度**　m 问 u 改，回调常数时 O(n+m+u+n√m+∛(n²um²))，空间 O(n+m+u)。
- **限制**　操作为 Q l r 或 R pos value，非空闭区间，初态为空，答案与维护顺序无关。
- **接口**　mo_updates(a,ops,add,del,get) 按询问顺序返回 int 答案。增删接收值，get 无参。
- **思路**　按两个端点块挂桶，桶内时间天然有序。先缩到交集，交换改值以移动时间，再向两端扩。
- **推导**　有询问时令块宽 B 至少是 n/√m 和 ∛(n²u/m)。两端桶数的乘积为 O(m+1)，输入按时间入桶，反转隔一个非空桶。左右位置移动量 O(mB+n²/B)，时间移动量 O(u(1+n/B)²)。
- **测试**　[offline_mo](tests/offline_mo.cpp)

```cpp
inline vector<int> mo_updates(vector<int> a, const vector<array<int, 3>>& ops, auto add,
                              auto del, auto get) {
    int m = ranges::count(ops, 'Q', [](auto& o) { return o[0]; });
    if (!m) return {};
    int n = ssize(a) - 1, u = ssize(ops) - m;
    int b = max(n / sqrtl(m), cbrtl((long double)n * n * u / m)) + 1, k = n / b + 1;
    vector<vector<array<int, 4>>> row(k * k);
    vector<pair<int, int>> change;
    int id = 0;
    for (auto [op, x, y] : ops)
        if (op == 'Q') {
            int i = x / b, j = y / b;
            row[i * k + (i & 1 ? k - 1 - j : j)].push_back(
                {x, y, (int)change.size(), id++});
        } else
            change.emplace_back(x, y);
    vector<int> ans(m);
    int l = 1, r = 0, t = 0;
    auto apply = [&](int i) {
        auto& [p, v] = change[i];
        if (l <= p && p <= r) del(a[p]), add(v);
        swap(a[p], v);
    };
    bool rev = false;
    for (auto& q : row)
        if (!q.empty()) {
            if (rev) ranges::reverse(q);
            rev = !rev;
            for (auto [x, y, z, i] : q) {
                if (x > r || y < l) {
                    while (l <= r) del(a[l++]);
                    l = x;
                    r = x - 1;
                }
                // 先缩到交集，改时间后再扩展。
                while (l < x) del(a[l++]);
                while (r > y) del(a[r--]);
                while (t < z) apply(t++);
                while (t > z) apply(--t);
                while (l > x) add(a[--l]);
                while (r < y) add(a[++r]);
                ans[i] = get();
            }
        }
    return ans;
}

signed main() {
    int s = 0;
    auto ans = mo_updates({0, 2, 3}, {{'R', 1, 5}, {'Q', 1, 2}},
        [&](int v) { s += v; }, [&](int v) { s -= v; }, [&] { return s; });
}
```

<a id="a57"></a>

### 01.57　带修改区间数颜色

[`data_structure/distinct_with_updates.hpp`](algo/data_structure/distinct_with_updates.hpp) · 67 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线求每次询问时区间中不同值的个数。
- **复杂度**　除带修改莫队外，离散化 O((n+u) log(n+u+1))，总空间 O(n+m+u)。
- **限制**　数组从 1 开始，操作是 Q l r 或 R pos value，允许任意 int 值。
- **接口**　distinct_with_updates(a,ops) 返回每个询问的答案，不改变输入。
- **思路**　将初值和改值的地址一起排序，按地址就地写回编号。频次在零和一之间变化才改答案。
- **测试**　[offline_mo](tests/offline_mo.cpp)
- **整题**　[offline_colors](examples/offline_colors.cpp)

```cpp
inline vector<int> mo_updates(vector<int> a, const vector<array<int, 3>>& ops, auto add,
                              auto del, auto get) {
    int m = ranges::count(ops, 'Q', [](auto& o) { return o[0]; });
    if (!m) return {};
    int n = ssize(a) - 1, u = ssize(ops) - m;
    int b = max(n / sqrtl(m), cbrtl((long double)n * n * u / m)) + 1, k = n / b + 1;
    vector<vector<array<int, 4>>> row(k * k);
    vector<pair<int, int>> change;
    int id = 0;
    for (auto [op, x, y] : ops)
        if (op == 'Q') {
            int i = x / b, j = y / b;
            row[i * k + (i & 1 ? k - 1 - j : j)].push_back(
                {x, y, (int)change.size(), id++});
        } else
            change.emplace_back(x, y);
    vector<int> ans(m);
    int l = 1, r = 0, t = 0;
    auto apply = [&](int i) {
        auto& [p, v] = change[i];
        if (l <= p && p <= r) del(a[p]), add(v);
        swap(a[p], v);
    };
    bool rev = false;
    for (auto& q : row)
        if (!q.empty()) {
            if (rev) ranges::reverse(q);
            rev = !rev;
            for (auto [x, y, z, i] : q) {
                if (x > r || y < l) {
                    while (l <= r) del(a[l++]);
                    l = x;
                    r = x - 1;
                }
                // 先缩到交集，改时间后再扩展。
                while (l < x) del(a[l++]);
                while (r > y) del(a[r--]);
                while (t < z) apply(t++);
                while (t > z) apply(--t);
                while (l > x) add(a[--l]);
                while (r < y) add(a[++r]);
                ans[i] = get();
            }
        }
    return ans;
}

inline vector<int> distinct_with_updates(vector<int> a, vector<array<int, 3>> ops) {
    vector<int*> p;
    for (int& x : a) p.push_back(&x);
    for (auto& [op, x, y] : ops)
        if (op == 'R') p.push_back(&y);
    ranges::sort(p, {}, [](int* x) { return *x; });
    int d = 0, last = 0, ans = 0;
    for (int* x : p) {
        if (*x != last) ++d, last = *x;
        *x = d;
    }
    vector<int> count(d + 1);
    auto add = [&](int x) { ans += !count[x]++; };
    auto del = [&](int x) { ans -= !--count[x]; };
    return mo_updates(move(a), ops, add, del, [&] { return ans; });
}

signed main() {
    auto a = distinct_with_updates({0, 1, 1}, {{'R', 1, 2}, {'Q', 1, 2}});
}
```

<a id="a58"></a>

### 01.58　回滚莫队

[`data_structure/rollback_mo.hpp`](algo/data_structure/rollback_mo.hpp) · 42 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线处理只便于加入和按栈撤销的区间统计。
- **复杂度**　m 问，回调常数时 O(n+m+n√m)，空间 O(n+m)。
- **限制**　1≤l≤r≤n，能开 n+1 项。init 的类型能默认构造、复制和赋值。初态为空。永久段正序，临时段倒序加入。
- **接口**　rollback_mo(n,q,init,add,undo) 依序返回与 init 同类型的各答案。add(i,cur) 返回新值，undo(i) 严格逆序撤销。
- **思路**　块右边永久段向右单调延长。块内临时段倒序加入，从永久段统计量继续计算，记录答案后逆序撤销。
- **测试**　[offline_mo](tests/offline_mo.cpp)

```cpp
inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo) {
    vector<decltype(init)> ans(q.size());
    if (q.empty()) return ans;
    auto [b, head, next] = mo_order(n, ssize(q), [&](int i) { return q[i]; }, true);
    int mid = -1;
    for (int p : head) {
        mid += b;
        int r = mid;
        auto best = init;
        for (int i = p; i >= 0; i = next[i]) {
            auto [x, y] = q[i];
            while (r < y) best = add(++r, best);
            auto cur = best;
            for (int j = min(y, mid); j >= x; --j) cur = add(j, cur);
            ans[i] = cur;
            for (int j = x; j <= min(y, mid); ++j) undo(j);
        }
        while (r > mid) undo(r--);
    }
    return ans;
}

signed main() {
    auto a = rollback_mo(4, {{1, 4}}, 0LL,
        [](int i, int s) { return s + i; }, [](int) {});
}
```

<a id="a59"></a>

### 01.59　区间等值最远距离

[`data_structure/equal_span.hpp`](algo/data_structure/equal_span.hpp) · 74 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求一批闭区间内两端值相同的最大下标差。
- **复杂度**　时间 O(n log(n+1)+n√m+m)，空间 O(n+m)。
- **限制**　元素可负，取同一位置得到零。
- **接口**　equal_span(a,q) 按原顺序返回答案，q 无占位。
- **思路**　永久端保留首次位置。临时端只向左加，最大位置最先加入、最后撤销，所以不用历史栈。
- **测试**　[offline_mo](tests/offline_mo.cpp)

```cpp
inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo) {
    vector<decltype(init)> ans(q.size());
    if (q.empty()) return ans;
    auto [b, head, next] = mo_order(n, ssize(q), [&](int i) { return q[i]; }, true);
    int mid = -1;
    for (int p : head) {
        mid += b;
        int r = mid;
        auto best = init;
        for (int i = p; i >= 0; i = next[i]) {
            auto [x, y] = q[i];
            while (r < y) best = add(++r, best);
            auto cur = best;
            for (int j = min(y, mid); j >= x; --j) cur = add(j, cur);
            ans[i] = cur;
            for (int j = x; j <= min(y, mid); ++j) undo(j);
        }
        while (r > mid) undo(r--);
    }
    return ans;
}

struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

inline vector<int> equal_span(const vector<int>& a, const vector<pair<int, int>>& q) {
    auto id = Ranks(a).id;
    vector<pair<int, int>> span(a.size());
    auto add = [&](int i, int best) {
        auto& [l, r] = span[id[i]];
        l = r ? l : i;
        r = max(r, i);
        return max(best, r - min(l, i));
    };
    // 撤销临时段时，最先加入的同色点最后删除。永久段整段清空。
    auto undo = [&](int i) {
        auto& r = span[id[i]].second;
        r = r == i ? 0 : r;
    };
    return rollback_mo(ssize(a) - 1, q, 0LL, add, undo);
}

signed main() {
    auto a = equal_span({0, 2, 5, 2}, {{1, 3}});
}
```

<a id="a60"></a>

### 01.60　区间最大频次乘积

[`data_structure/max_frequency_product.hpp`](algo/data_structure/max_frequency_product.hpp) · 66 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求一批闭区间内值乘以其出现次数的最大值。
- **复杂度**　时间 O(n log(n+1)+n√m+m)，空间 O(n+m)。
- **限制**　元素须非负，结果为 i128。
- **接口**　max_frequency_product(a,q) 按原顺序返回答案，q 无占位。
- **思路**　非负使每个贡献只增不减。临时答案用局部变量，撤销只需减频次。
- **测试**　[offline_mo](tests/offline_mo.cpp)
- **整题**　[offline_product](examples/offline_product.cpp)

```cpp
inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo) {
    vector<decltype(init)> ans(q.size());
    if (q.empty()) return ans;
    auto [b, head, next] = mo_order(n, ssize(q), [&](int i) { return q[i]; }, true);
    int mid = -1;
    for (int p : head) {
        mid += b;
        int r = mid;
        auto best = init;
        for (int i = p; i >= 0; i = next[i]) {
            auto [x, y] = q[i];
            while (r < y) best = add(++r, best);
            auto cur = best;
            for (int j = min(y, mid); j >= x; --j) cur = add(j, cur);
            ans[i] = cur;
            for (int j = x; j <= min(y, mid); ++j) undo(j);
        }
        while (r > mid) undo(r--);
    }
    return ans;
}

struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

inline vector<i128> max_frequency_product(const vector<int>& a,
                                          const vector<pair<int, int>>& q) {
    auto id = Ranks(a).id;
    vector<int> count(a.size());
    auto add = [&](int i, i128 best) { return max(best, (i128)a[i] * ++count[id[i]]); };
    auto undo = [&](int i) { --count[id[i]]; };
    return rollback_mo(ssize(a) - 1, q, i128{}, add, undo);
}

signed main() {
    auto a = max_frequency_product({0, 2, 5, 2}, {{1, 3}});
}
```

<a id="a61"></a>

### 01.61　树上莫队

[`data_structure/tree_mo.hpp`](algo/data_structure/tree_mo.hpp) · 126 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线统计树上路径，用一个按点切换的操作移动端点。
- **复杂度**　含树剖，回调常数时 O(n+m+n√m)，空间 O(n+m)。
- **限制**　无向树，点路径含两端，初态为空。toggle(u) 翻转点 u 的在场状态，移动中点集未必连通，答案只依赖最终点集。
- **接口**　tree_mo(h,paths,toggle,get) 对每条路径调用 get() 取 int 答案。
- **思路**　按进入时刻分桶。固定另一端 w，跨过一条父子边时，若 w 在子树内则切换父亲，否则切换儿子。
- **推导**　双欧拉进入时刻与 2in−depth 只差常数，两个时刻的差至少是两点的树距。端点在一条父子边上移动，另一个端点所在一侧保持不动，另一侧的边端点恰是唯一改变的点。任意两次切换可交换，因此可以从两头向上爬。
- **测试**　[offline_mo](tests/offline_mo.cpp)

```cpp
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline vector<int> tree_mo(const Hld& h, vector<pair<int, int>> q, auto toggle,
                           auto get) {
    if (q.empty()) return {};
    auto entry = [&](int u) { return 2 * h.in[u] - h.depth[u]; };
    auto [b, head, ans] = mo_order(entry(h.rev[h.n]), ssize(q), [&](int i) {
        auto& [u, v] = q[i];
        if (h.in[u] > h.in[v]) swap(u, v);
        return pair{entry(u), entry(v)};
    });
    // 固定 w 跨过 u 与父亲的边，路径只需切换其中一个端点。
    auto walk = [&](int u, int v, int w) {
        while (u != v) {
            if (h.in[u] < h.in[v]) swap(u, v);
            int p = h.parent[u];
            toggle(h.is_ancestor(u, w) ? p : u);
            u = p;
        }
    };
    int x = h.root, y = x;
    toggle(x);
    for (int i : head)
        while (i >= 0) {
            auto [u, v] = q[i];
            walk(x, u, y);
            walk(y, v, u);
            x = u, y = v;
            i = exchange(ans[i], get());
        }
    return ans;
}

signed main() {
    Hld h({{}, {2}, {1}});
    int s = 0;
    vector<int> on(3);
    auto flip = [&](int u) { s += (on[u] ^= 1) ? 1 : -1; };
    auto a = tree_mo(h, {{1, 2}}, flip, [&] { return s; });
    assert(a.back() == 2);
}
```

<a id="a62"></a>

### 01.62　树上路径数颜色

[`data_structure/path_distinct.hpp`](algo/data_structure/path_distinct.hpp) · 154 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线求每条路径的不同颜色数。
- **复杂度**　时间 O(n log(n+1)+n√m+m)，空间 O(n+m)。
- **限制**　无向树，颜色数组从 1 开始。允许换根建树和同点查询。
- **接口**　path_distinct(h,color,paths) 返回路径上不同颜色数，包含两端和最近公共祖先。
- **思路**　以非零离散编号的正负表示当前是否在路径上。借离散表存频次，跨越零次时更新答案。
- **测试**　[offline_mo](tests/offline_mo.cpp)
- **整题**　[offline_tree_colors](examples/offline_tree_colors.cpp)

```cpp
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline vector<int> tree_mo(const Hld& h, vector<pair<int, int>> q, auto toggle,
                           auto get) {
    if (q.empty()) return {};
    auto entry = [&](int u) { return 2 * h.in[u] - h.depth[u]; };
    auto [b, head, ans] = mo_order(entry(h.rev[h.n]), ssize(q), [&](int i) {
        auto& [u, v] = q[i];
        if (h.in[u] > h.in[v]) swap(u, v);
        return pair{entry(u), entry(v)};
    });
    // 固定 w 跨过 u 与父亲的边，路径只需切换其中一个端点。
    auto walk = [&](int u, int v, int w) {
        while (u != v) {
            if (h.in[u] < h.in[v]) swap(u, v);
            int p = h.parent[u];
            toggle(h.is_ancestor(u, w) ? p : u);
            u = p;
        }
    };
    int x = h.root, y = x;
    toggle(x);
    for (int i : head)
        while (i >= 0) {
            auto [u, v] = q[i];
            walk(x, u, y);
            walk(y, v, u);
            x = u, y = v;
            i = exchange(ans[i], get());
        }
    return ans;
}

struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

inline vector<int> path_distinct(const Hld& h, const vector<int>& color,
                                 const vector<pair<int, int>>& q) {
    auto [cnt, id] = Ranks(color);
    ranges::fill(cnt, 0);
    int total = 0;
    auto toggle = [&](int u) {
        int& x = id[u];
        if (x > 0)
            total += !cnt[x]++;
        else
            total -= !--cnt[-x];
        x = -x;
    };
    return tree_mo(h, q, toggle, [&] { return total; });
}

signed main() {
    Hld h({{}, {2}, {1}});
    cout << path_distinct(h, {0, 5, 6}, {{1, 2}})[0];
}
```

<a id="a63"></a>

### 01.63　闭区间端点与点的联合扫描

[`data_structure/scan_axes.hpp`](algo/data_structure/scan_axes.hpp) · 34 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　逐维访问坐标递增的下界、点、上界，统一处理等坐标。
- **复杂度**　n 点 m 问，每维 O(n+m+2048) 时间另加 n+2m 次回调，额外空间 O(n+m+2048)。
- **限制**　列表及维号从 0 开始，dims 为维号初始化列表。点的前 D 项是坐标，询问恰有 2D 项，先 D 个下界再 D 个上界。
- **接口**　scan_axes(p,q,dims,visit) 回调 visit(d,i,point)。点编号原样，下界 j−m，上界 n+j。
- **思路**　同坐标的下界先于所有点，点先于上界，所以两次前缀相减恰含两端。两数组在各轴重复使用。
- **推导**　下界为 LLONG_MIN 也不必减一。负编号、点和大编号依次放入序列，同键时稳定排序保持这三个阶段。回调使用同一套编号，可用 i+m 将三段映射为连续槽。
- **测试**　[offline_dominance](tests/offline_dominance.cpp)

```cpp
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

inline void scan_axes(const auto& p, const auto& q, initializer_list<int> dims,
                      auto visit) {
    int n = ssize(p), m = ssize(q);
    vector<pair<int, int>> a(n + 2 * m), b;
    // 负编号为下界，点排在上下界之间。稳定排序即闭区间。
    for (int d : dims) {
        for (int i = 0; i < n; i++) a[i + m] = {p[i][d], i};
        for (int i = 0; i < m; i++)
            a[i] = {q[i][d], i - m}, a[n + m + i] = {q[i][d + q[i].size() / 2], n + i};
        radix_sort(a, b);
        for (auto [x, i] : a) visit(d, i, i >= 0 && i < n);
    }
}

signed main() {
    vector<array<int, 2>> p{{1, 2}};
    vector<array<int, 4>> q{{0, 0, 1, 2}};
    scan_axes(p, q, {1, 0}, [](int, int i, bool) { cout << i << " "; });
}
```

<a id="a64"></a>

### 01.64　二维偏序与矩形点权和

[`data_structure/rectangle_sum.hpp`](algo/data_structure/rectangle_sum.hpp) · 56 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　计算多个闭矩形内的点权和。
- **复杂度**　n 点 m 问，时间 O((n+m) log(n+2))，空间 O(n+m+2048)。
- **限制**　列表无占位，下界不超过上界，坐标与点权可取 int 极值。点数不超过 INT32_MAX。
- **接口**　rectangle_sum(p,q) 返回原序 i128 列表。点为 (x,y,w)，询问为 (x1,y1,x2,y2)。
- **思路**　横轴每两个询问边界之间的点共用一槽。纵轴遇点更新，遇询问上下界将两次前缀相减，下界交换减数和被减数。
- **推导**　纵轴下界处要扣除横轴区间的点权和，交换横轴两前缀的顺序即可。纵向查询只在两次访问点的间隔内读取，因此每个横轴连续点段的精细坐标都可以省掉。
- **测试**　[offline_dominance](tests/offline_dominance.cpp)

```cpp
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

inline void scan_axes(const auto& p, const auto& q, initializer_list<int> dims,
                      auto visit) {
    int n = ssize(p), m = ssize(q);
    vector<pair<int, int>> a(n + 2 * m), b;
    // 负编号为下界，点排在上下界之间。稳定排序即闭区间。
    for (int d : dims) {
        for (int i = 0; i < n; i++) a[i + m] = {p[i][d], i};
        for (int i = 0; i < m; i++)
            a[i] = {q[i][d], i - m}, a[n + m + i] = {q[i][d + q[i].size() / 2], n + i};
        radix_sort(a, b);
        for (auto [x, i] : a) visit(d, i, i >= 0 && i < n);
    }
}

inline vector<i128> rectangle_sum(const vector<array<int, 3>>& p,
                                  const vector<array<int, 4>>& q) {
    int n = p.size(), m = q.size();
    if (!n || !m) return vector<i128>(m);
    vector<int32_t> rank(n + 2 * m);
    vector<i128> bit(n + 1), ans(m);
    // 两个查询端点之间的一段点共用一个横坐标槽。
    int h = 0;
    bool prev = false;
    scan_axes(p, q, {0, 1}, [&](int d, int k, bool point) {
        if (!d)
            rank[k + m] = (h += point && !prev), prev = point;
        else if (point) {
            for (int i = rank[k + m]; i <= h; i += i & -i) bit[i] += p[k][2];
        } else {
            int j = k < 0 ? k + m : k - n, l = rank[j], r = rank[n + m + j];
            if (k < 0) swap(l, r);
            for (; r; r -= r & -r) ans[j] += bit[r];
            for (; l; l -= l & -l) ans[j] -= bit[l];
        }
    });
    return ans;
}

signed main() {
    cout << (rectangle_sum({{1, 1, 4}}, {{1, 1, 2, 3}})[0] == 4);
}
```

<a id="a65"></a>

### 01.65　三维偏序与长方体点权和

[`data_structure/box_sum.hpp`](algo/data_structure/box_sum.hpp) · 104 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　计算闭长方体中的点权和。
- **复杂度**　n 点 m 问，N=n+4m，时间 O(N log²(N+2))，空间 O(N+2048)。
- **限制**　列表无占位，下界不超过上界。坐标及权任取 int，N 不超过 INT32_MAX。
- **接口**　box_sum(p,q) 返回原序 i128 列表。点为 (x,y,z,w)，询问为 (x1,y1,z1,x2,y2,z2)。
- **思路**　沿 z 压槽。每问给两个 x 端点各留两个序号，按 y 序生成四个事件。按序号稳定分治，左点更新右问，通过交换 z 两端实现容斥。
- **推导**　点和排在它之后的角事件只在横向首次分属左右半边时相遇。进入递归前稳定分流，仍按纵向次序扫描。最小坐标无需取前驱，最小权值也无需取相反数。
- **测试**　[offline_dominance](tests/offline_dominance.cpp)

```cpp
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

inline void scan_axes(const auto& p, const auto& q, initializer_list<int> dims,
                      auto visit) {
    int n = ssize(p), m = ssize(q);
    vector<pair<int, int>> a(n + 2 * m), b;
    // 负编号为下界，点排在上下界之间。稳定排序即闭区间。
    for (int d : dims) {
        for (int i = 0; i < n; i++) a[i + m] = {p[i][d], i};
        for (int i = 0; i < m; i++)
            a[i] = {q[i][d], i - m}, a[n + m + i] = {q[i][d + q[i].size() / 2], n + i};
        radix_sort(a, b);
        for (auto [x, i] : a) visit(d, i, i >= 0 && i < n);
    }
}

inline vector<i128> box_sum(const vector<array<int, 4>>& p,
                            const vector<array<int, 6>>& q) {
    int n = p.size(), m = q.size();
    if (!n || !m) return vector<i128>(m);
    vector<int32_t> z(n + 2 * m), x(n + 2 * m);
    // t 为横向次序。k 为负表示点 ~k，否则是询问编号，贡献为前缀 r 减前缀 l。
    struct Event {
        int32_t t, k, l, r;
    };
    vector<Event> a;
    a.reserve(n + 4 * m);
    int h = 0, t = 0;
    bool prev = false;
    // 先压 z，再给每个 x 端点预留两个位置，最后照 y 序发出事件。
    scan_axes(p, q, {2, 0, 1}, [&](int d, int i, bool point) {
        int j = i + m;
        if (d == 2)
            z[j] = (h += point && !prev), prev = point;
        else if (!d)
            x[j] = t, t += 2 - point;
        else if (point)
            a.push_back({x[j], (int32_t)~i, z[j], 0});
        else {
            int32_t k = i < 0 ? j : i - n, u = k, w = n + m + k, l = z[u], r = z[w];
            if (i >= n) swap(l, r);
            a.push_back({x[u] + (i >= n), k, l, r});
            a.push_back({x[w] + (i >= n), k, r, l});
        }
    });
    vector<Event> b(a.size());
    vector<i128> bit(h + 1), ans(m);
    auto cdq = [&](auto&& self, int l, int r, auto& a, auto& b) -> void {
        if (r - l <= 20) {
            for (int i = l; i < r; ++i)
                if (a[i].k >= 0) {
                    auto [t, k, u, v] = a[i];
                    for (int j = l; j < i; ++j)
                        if (a[j].k < 0 && a[j].t < t) {
                            int x = a[j].l, w = p[~a[j].k][3];
                            ans[k] += (i128)w * ((x <= v) - (x <= u));
                        }
                }
            return;
        }
        int m = (l + r) / 2, u = l, v = m;
        for (int i = l; i < r; ++i) {
            auto [t, k, x, y] = a[i];
            if (t < m) {
                b[u++] = a[i];
                if (k < 0) {
                    int w = p[~k][3];
                    for (; x <= h; x += x & -x) bit[x] += w;
                }
            } else {
                b[v++] = a[i];
                if (k >= 0) {
                    for (; x; x -= x & -x) ans[k] -= bit[x];
                    for (; y; y -= y & -y) ans[k] += bit[y];
                }
            }
        }
        // 从所有更新点清空。非零祖先总能从某一条全非零路径到达。
        for (int i = l; i < m; ++i)
            if (b[i].k < 0)
                for (int x = b[i].l; x <= h && bit[x]; x += x & -x) bit[x] = 0;
        self(self, l, m, b, a);
        self(self, m, r, b, a);
    };
    cdq(cdq, 0, a.size(), a, b);
    return ans;
}

signed main() {
    cout << (box_sum({{1, 2, 3, 7}}, {{0, 0, 0, 1, 2, 3}})[0] == 7);
}
```

<a id="a66"></a>

### 01.66　四维偏序优化 DP

[`data_structure/dominance_chain.hpp`](algo/data_structure/dominance_chain.hpp) · 89 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求四坐标均不降的非空链最大权值。
- **复杂度**　最坏时间 O(n log³(n+2))，空间 O(n)。
- **限制**　无占位，最多 INT32_MAX 个点。坐标和权值任取 int，重合点可以相接。
- **接口**　dominance_chain(p) 返回 optional&lt;i128&gt;，每项为 (x,y,z,t,w)。空集返回空，否则必须选点。
- **思路**　有正权时删去非正点。外层按字典序做左解、跨中、右解。跨中保持 y 序，按 z 秩分治，用 t 秩的前缀最大值转移。
- **推导**　算完点 v 的所有前驱贡献后才加自身权。左半只能给右半转移，按 y 扫描时首个左点若已排在整个右段之后，整次跨中均无贡献。先读这个条件再递归，避免复用空间时读错。
- **测试**　[offline_dominance](tests/offline_dominance.cpp)

```cpp
inline optional<i128> dominance_chain(vector<array<int, 5>> p) {
    if (p.empty()) return nullopt;
    int hi = LLONG_MIN;
    i128 total = 0;
    erase_if(p, [&](const auto& a) {
        hi = max(hi, a[4]);
        total += max(0LL, a[4]);
        return a[4] <= 0;
    });
    if (p.empty()) return hi;
    ranges::sort(p);
    int n = p.size();
    auto desc = [](auto& a, auto& b) {
        return a[1] > b[1] || a[2] > b[2] || a[3] > b[3];
    };
    if (ranges::adjacent_find(p, desc) == p.end()) return total;
    for (int d : {1, 2, 3})
        if (ranges::adjacent_find(p, [&](auto& a, auto& b) { return a[d] <= b[d]; }) ==
            p.end())
            return hi;
    vector<int32_t> id(n);
    iota(id.begin(), id.end(), 0LL);
    // 同值按外层次序打破平局，z 和 t 只需比较严格秩。最后留下 y 序。
    for (int d : {3, 2, 1}) {
        ranges::sort(id, {}, [&](int i) { return pair{p[i][d], i}; });
        if (d != 1)
            for (int j = 0; j < n; j++) p[id[j]][d] = j + 1;
    }
    id.resize(3 * n);
    auto run = [&]<class T>(T) {
        vector<T> dp(n), bit(n + 1);
        auto solve = [&](auto&& self, int l, int r, int32_t* a) -> void {
            int k = r - l, m = (l + r) / 2;
            if (k == 1) return void(dp[l] += p[l][4]);
            // 父序、右序、左序依次排开。左递归完成后，它的空间可供 cross 使用。
            auto right = a + k, left = right + (r - m);
            partition_copy(a, a + k, left, right, [&](int x) { return x < m; });
            // 只有所有右点均排在所有左点前面时，才不可能按 y 转移。
            bool can = left[0] != a[r - m];
            self(self, l, m, left);
            auto cross = [&](auto&& rec, int32_t* a, int32_t* b, int k, int l,
                             int r) -> void {
                if (k <= 44) {
                    for (int i = 0; i < k; i++)
                        if (a[i] >= m) {
                            int x = a[i];
                            for (int j = 0; j < i; j++) {
                                int y = a[j];
                                if (y < m && dp[y] > dp[x] && p[y][2] < p[x][2] &&
                                    p[y][3] < p[x][3])
                                    dp[x] = dp[y];
                            }
                        }
                    return;
                }
                int mid = (l + r) / 2, u = 0, v = 0;
                for (int i = 0; i < k; i++) {
                    int x = a[i], t = p[x][3];
                    if (p[x][2] <= mid) {
                        a[u++] = x;
                        if (x < m)
                            for (; t <= n && bit[t] < dp[x]; t += t & -t) bit[t] = dp[x];
                    } else {
                        b[v++] = x;
                        if (x >= m)
                            for (; t; t -= t & -t) dp[x] = max(dp[x], bit[t]);
                    }
                }
                for (int i = 0; i < u; i++)
                    if (a[i] < m)
                        for (int t = p[a[i]][3]; t <= n && bit[t]; t += t & -t)
                            bit[t] = 0;
                // 两个前缀分存左右子序，每个子序恰能借用另一个数组的空后缀。
                rec(rec, a, b + v, u, l, mid);
                rec(rec, b, a + u, v, mid + 1, r);
            };
            if (can) cross(cross, a, left, k, 1, n);
            self(self, m, r, right);
        };
        solve(solve, 0, n, id.data());
        return ranges::max(dp);
    };
    return total <= LLONG_MAX ? run(0LL) : run(i128{});
}

signed main() {
    auto best = dominance_chain({{1, 2, 3, 4, -5}});
    assert(best && *best == -5);
}
```

<a id="a67"></a>

### 01.67　高维严格偏序

[`data_structure/strict_dominance.hpp`](algo/data_structure/strict_dominance.hpp) · 75 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求每个向量严格支配的其他向量集合。
- **复杂度**　n 点 d 维，时间 O(d(n+n²/64+2048))，额外空间 O(n+n²/64+2048) 个字。
- **限制**　输入点和维度均从 1 开始，至少一维，适合能存下平方位数的规模。
- **接口**　strict_dominance(a) 返回 s，s[i][j] 为真当且仅当每维 d 均有 a[i][d]&gt;a[j][d]。按原编号读取整行位集 s[i].w 需传第二参 true。
- **思路**　默认按首维秩存储。第二维只复制严格更小的首秩前缀，以后逐维求交并截去尾零字。扫描时先查询同值组再将整组激活。
- **推导**　首维等值点分配不同的秩，但各自只保留整个同值组之前的秩。若第二维已见的最小首秩也不在前缀内，直接留空。整行模式以原编号为秩，不需要逐位还原。
- **测试**　[offline_dominance](tests/offline_dominance.cpp)

```cpp
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

struct DominanceRow {
    vector<u64> w;
    shared_ptr<vector<int>> rank;
    bool operator[](int j) const {
        int k = (*rank)[j];
        return k / 64 < ssize(w) && (w[k / 64] >> (k % 64) & 1);
    }
};
// full 为真时 w 保留原编号的完整位集。
inline vector<DominanceRow> strict_dominance(const vector<vector<int>>& a,
                                             bool full = false) {
    int n = max<int>(0, ssize(a) - 1);
    auto rank = make_shared<vector<int>>(n + 1);
    vector<DominanceRow> ans(n + 1, {{}, rank});
    auto& id = *rank;
    vector<int> end(n + 1, n);
    // 压缩布局只记首维严格小于的个数，到第二维才按需分配。
    int first = 1 + (!full && n && ssize(a[1]) > 2);
    vector<pair<int, int>> p(n), tmp;
    for (int d = 1; n && d < ssize(a[1]); ++d) {
        for (int i = 1; i <= n; ++i) p[i - 1] = {a[i][d], i};
        radix_sort(p, tmp);
        bool live = false;
        vector<u64> seen(n / 64 + 1);
        int j = 0, t = 1, lo = n + 1;
        for (auto [v, i] : p) {
            while (p[j].first < v) {
                int h = id[p[j++].second];
                lo = min(lo, h);
                seen[h / 64] |= 1ULL << (h % 64);
            }
            auto& w = ans[i].w;
            if (d == 1) {
                id[i] = full ? i : t++;
                if (!full) end[i] = j;
                if (d < first) continue;
            }
            if (d == first) {
                int k = end[i];
                if (k >= lo) {
                    w.assign(seen.begin(), seen.begin() + k / 64 + 1);
                    w.back() &= ~0ULL >> (63 - k % 64);
                }
            } else {
                for (int k = 0; k < ssize(w); ++k) w[k] &= seen[k];
                while (!w.empty() && !w.back()) w.pop_back();
            }
            live |= !w.empty();
        }
        if (!live && (d >= first || !j)) break;
    }
    if (full)
        for (auto& row : ans) row.w.resize(n / 64 + 1);
    return ans;
}

signed main() {
    auto s = strict_dominance({{}, {0, 1, 2}, {0, 2, 4}});
    cout << s[2][1];
}
```

<a id="a68"></a>

### 01.68　赋值与区间第 k 小的整体二分

[`data_structure/parallel_kth.hpp`](algo/data_structure/parallel_kth.hpp) · 85 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线求区间第 k 小，支持单点赋值。
- **复杂度**　数组与操作共 N，分治深度 D=O(64+log N)。时间 O(DN log(N+1))，无修改时 O(DN)。空间 O(N)。
- **限制**　数组从 1 起，k 在 1 到区间长度之间。数组长度加赋值数、询问数均不超过 INT32_MAX。数值任取 int。
- **接口**　parallel_kth(a,ops) 接收 Q l r k 与 C pos value 0，按 Q 顺序返回。两输入均保留。
- **思路**　一槽代表一次写入。同位置各槽相邻。高频候选放在分界旁，其余按均值切。槽和操作一起稳定分流，第一次左修改前直接查前缀和。
- **推导**　先按值分槽，c[x] 是前 x 个槽中分到左边的个数。若左侧活跃槽少于 k 个，扣除该数再向右。赋值的删除和激活可能分居两侧，不能随意成对抵消。负数均值要向下取整。
- **测试**　[offline_dominance](tests/offline_dominance.cpp)
- **整题**　[offline_kth](examples/offline_kth.cpp)

```cpp
inline vector<int> parallel_kth(const vector<int>& a, const vector<array<int, 4>>& ops) {
    struct E {
        int32_t x, j;
        int y;
    };
    // 各位置的写入在槽区连续。c 暂存右端点，f 暂存当前活跃槽。
    vector<int> ans;
    vector<int32_t> c(a.size());
    for (auto [o, x, y, k] : ops)
        if (o == 'C') ++c[x];
    for (int i = 1; i < ssize(a); ++i) c[i] += c[i - 1] + 1;
    int n = c.empty() ? 0 : c.back();
    c.resize(n + 1);
    vector<int32_t> f(n + 1);
    vector<E> e;
    e.reserve(2 * n + ops.size() + 1 - a.size());
    e.resize(n);
    for (int i = 1; i < ssize(a); ++i) e[f[i] = c[i - 1]] = {1, -1, a[i]};
    for (auto [o, x, y, k] : ops) {
        if (o == 'Q')
            e.push_back({c[x - 1], int32_t(ans.size()), c[y]}), ans.push_back(k);
        else {
            e.push_back({f[x] + 1, -1, -1});
            e[++f[x]] = {0, -1, y};
            e.push_back({f[x] + 1, -1, 1});
        }
    }

    vector<E> b(e.size());
    auto go = [&](auto&& self, int l, int r, int n, auto& e, auto& b) -> void {
        while (l + n < r && e[r - 1].j < 0) --r;
        if (l + n == r) return;
        // 先消去不同值。高频候选放到边界，其余按均值下取整。
        int cand = 0, d = 0;
        i128 total = 0;
        for (int i = l; i < l + n; ++i) {
            int y = e[i].y;
            total += y;
            if (!d) cand = y;
            d += cand == y ? 1 : -1;
        }
        if (d == n) {
            for (int i = l + n; i < r; ++i)
                if (e[i].j >= 0) ans[e[i].j] = cand;
            return;
        }
        int m = 4 * d >= n ? cand - (i128(cand) * n > total)
                           : (total - (total < 0 ? n - 1 : 0)) / n,
            p = l, q = r;
        for (int i = l; i < l + n; ++i) {
            bool left = e[i].y <= m;
            b[left ? p++ : --q] = e[i];
            int k = c[i - l + 1] = p - l;
            if (left) f[k] = f[k - 1] + e[i].x;
        }
        // c 映射到左边，x-c[x] 映射到右边。首次左修改时才把前缀和转为树状数组。
        bool changed = false;
        for (int i = l + n; i < r; ++i) {
            auto [x, j, y] = e[i];
            bool left;
            if (j >= 0) {
                int z = 0;
                for (int k = c[y]; k; k = changed ? k & (k - 1) : 0) z += f[k];
                for (int k = c[x]; k; k = changed ? k & (k - 1) : 0) z -= f[k];
                if (!(left = ans[j] <= z)) ans[j] -= z;
                y = left ? c[y] : y - c[y];
            } else if ((left = c[x] > c[x - 1])) {
                if (!exchange(changed, true))
                    for (int k = c[n]; k; --k) f[k] -= f[k & (k - 1)];
                for (int k = c[x]; k <= c[n]; k += k & -k) f[k] += y;
            }
            b[left ? p++ : --q] = {left ? c[x] : x - c[x], j, y};
        }
        // 槽和事件一起反转，两边都是先槽、后按时间排列的事件。
        reverse(b.begin() + p, b.begin() + r);
        self(self, l, p, c[n], b, e);
        self(self, p, r, n - c[n], b, e);
    };
    go(go, 0, ssize(e), n, e, b);
    return ans;
}

signed main() {
    auto v = parallel_kth({0, 1, 3}, {{'C', 1, 5}, {'Q', 1, 2, 1}});
}
```

<a id="a69"></a>

### 01.69　猫树分治与区间背包

[`data_structure/range_knapsack.hpp`](algo/data_structure/range_knapsack.hpp) · 77 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线求各闭区间内容量不超过给定值的 01 背包最优值。
- **复杂度**　剩余最大容量 C，m 次询问。最坏 O((n log(n+1)+m)(C+1)) 时间，O(n+m+C+S) 空间，S 为单组所存格数最大值。
- **限制**　物品从 1 起。体积、容量非负，允许负价值、零体积。每个所问答案须能用 int 表示。正价值物品全能装下或单点的询问不占背包表，其余须能开 C+1 格和快照。
- **接口**　range_knapsack(items,queries)，物品是 (体积,价值)，询问为 (l,r,c)。
- **思路**　按 l−1 和 r 的最高不同位分组，中心物品随逐问计算的一侧处理。另一侧只存有询问端点的行，容量截到该行所需上限和实际体积的较小值。
- **推导**　每个方向从外向内取所需容量的前缀最大值，再从内向外做背包。每次加法都来自一个真实询问的可行子集。给两侧的预算无需超过各自可选物品总体积。若逐问计算的一侧只有中心物品，则只比较预算区间的两端。
- **测试**　[dp](tests/dp.cpp)

```cpp
inline vector<int> range_knapsack(const vector<pair<int, int>>& items,
                                  const vector<array<int, 3>>& queries) {
    int n = ssize(items) - 1, cap = 0, high = 0;
    vector<int> ans(queries.size()), head(n + 1, -1), need(n + 1), at(n + 1);
    vector<i128> V(n + 1), W(n + 1);
    i128 free = 0;
    for (int i = 1; i <= n; i++) {
        auto [v, w] = items[i];
        if (w <= 0) v = w = 0;
        V[i] = V[i - 1] + v, W[i] = W[i - 1] + w;
        high = max(high, v ? w : 0), free += v ? 0 : w;
    }
    for (int j = 0; j < ssize(queries); j++) {
        auto [l, r, c] = queries[j];
        if (V[r] - V[l - 1] <= c)
            ans[j] = W[r] - W[l - 1];
        else if (l < r) {
            cap = max(cap, c);
            ans[j] = exchange(head[r & -bit_floor(u64((l - 1) ^ r))], j);
        }
    }
    // 最高不同位给出中心 m。ans 先串同组询问，预处理后 W 可改存单侧体积。
    auto solve = [&]<class T>(T) {
        vector<T> f, g;
        for (int m = 1; m <= n; m++) {
            if (head[m] < 0) continue;
            int lo = m, hi = m;
            for (int j = head[m]; j >= 0; j = ans[j]) {
                auto [l, r, c] = queries[j];
                lo = min(lo, l), hi = max(hi, r);
                for (int x : {l, m, r}) need[x] = max(need[x], c + 1);
            }
            i128 s[2]{}, v0 = V[m] - V[m - 1];
            for (int d : {-1, 1})
                for (int i = d > 0 ? hi : lo, h = 0; i != m; i -= d) {
                    W[i] = d > 0 ? V[i] - V[m] : V[m - 1] - V[i - 1];
                    s[d > 0] += at[i] = min<i128>(need[i], W[i] + 1);
                    need[i] = h = max(h, need[i]);
                }
            W[m] = at[m] = 0;
            int dir = s[0] < s[1] ? -1 : 1;
            g.resize(min(s[0], s[1]));
            // 保存侧的 at 从宽度改为行首，另一侧的 at 串起取反的询问编号。
            for (int j = head[m]; j >= 0;)
                j = exchange(ans[j], exchange(at[queries[j][dir < 0]], ~j));
            for (int d : {dir, -dir}) {
                int i = m + (d == dir ? d : 0);
                auto p = g.begin();
                f.assign(need[m], 0);
                for (; i != (d > 0 ? hi : lo) + d; i += d) {
                    auto [v, w] = items[i];
                    for (int k = exchange(need[i], 0) - 1; w > 0 && k >= v; k--)
                        f[k] = max<T>(f[k], f[k - v] + w);
                    if (d == dir)
                        p = copy_n(f.begin(), exchange(at[i], p - g.begin()), p);
                    else
                        for (int h = at[i]; h < 0;) {
                            auto [l, r, c] = queries[~h];
                            int x = dir > 0 ? r : l, best = f[c], z = at[x] + c;
                            int a = max<i128>(0, c - W[x]), b = min<i128>(c, W[i] + v0);
                            // 只有中心物品时，f 在 [a,b) 不变。
                            if (x != m && i == m) best = f[b] + g[z - b], b = a;
                            for (int k = a; x != m && k <= b; k++)
                                best = max<int>(best, f[k] + g[z - k]);
                            h = exchange(ans[~h], best);
                        }
                }
            }
        }
        return std::move(ans);
    };
    return free + cap * i128(high) <= UINT32_MAX ? solve(uint32_t{}) : solve(0LL);
}

signed main() {
    cout << range_knapsack({{}, {2, 3}, {1, 4}}, {{1, 2, 2}})[0];
}
```

<a id="tree"></a>

## 树

<a id="a70"></a>

### 02.01　重链剖分与祖先查询

[`tree/hld.hpp`](algo/tree/hld.hpp) · 76 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　把子树与路径映射为若干 DFS 序闭区间，支持 LCA、祖先和点权或边权操作。
- **复杂度**　预处理时间和空间 O(n)，LCA、跳祖先及分段时间 O(log n)，另计回调。
- **限制**　连通树，根深度为 0。路径回调接收闭区间，不保证访问顺序。边权映射到深端。从 u 到根，ok 只能由真变假。若 !ok(u) 则返回 0。
- **接口**　Hld(g,root) 提供 in、out、rev、parent、depth、size、heavy、top。lca(u,v) 求最近公共祖先，kth_ancestor(u,k) 越界返回 0。highest_ancestor(u,ok) 找向上单调失效的最高合法节点。path(u,v,f,edges) 调用 f(l,r) 并返回 LCA，边权模式跳过 LCA。
- **思路**　用 rev 暂存父先子后的顺序。倒序算大小，正序从父区间右端划分轻子树，重儿子紧随父亲。路径每次跳序号较晚的一端。
- **推导**　重儿子取子树最大的儿子，跨轻边向下时子树规模至少减半。若两端不同链，后一个点的链顶不可能是前一个点的祖先，否则前一个点落在这段连续的重链上。可整段处理后跳到链顶之父。
- **测试**　[string_trie](tests/string_trie.cpp) · [tree](tests/tree.cpp)
- **整题**　[data_structure_modes](examples/data_structure_modes.cpp) · [tree_hld](examples/tree_hld.cpp) · [tree_qtree](examples/tree_qtree.cpp)

```cpp
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

signed main() {
    Hld h({{}, {2}, {1}});
    cout << h.lca(1, 2);
}
```

<a id="a71"></a>

### 02.02　Schieber–Vishkin 常数时间 LCA

[`tree/lca_rmq.hpp`](algo/tree/lca_rmq.hpp) · 63 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　静态树上线性建表，常数时间求最近公共祖先。
- **复杂度**　预处理时间和空间 O(n)，每次查询 O(1)。
- **限制**　连通树，n ≤ INT32_MAX，使用四个 32 位数组。邻接表可存双向边或仅存儿子。
- **接口**　LcaRmq(g,root) 直接建表，或 LcaRmq(h) 复用已有树剖序。建好后无需保留 h。lca(u,v) 返回原编号。
- **思路**　子树内 lowbit 最大的 DFS 序为标签，同标签节点形成链。用掩码记录祖先各链对应的位，找到最近共同链并把两端提到该链上。
- **推导**　区间内 lowbit 最大的数 a 唯一，若 h 为其 lowbit，全区间严格位于 a−h 与 a+h 之间。因此后代标签保留 a 高于 h 的全部位。取掩码交集中不低于标签异或最高位的最低位，得到最近共同链，再经下一层链顶之父跳入该链。
- **测试**　[tree](tests/tree.cpp)

```cpp
struct LcaRmq {
    vector<unsigned> in, label, mask, up;
    static unsigned low(unsigned x) { return x & -x; }

    explicit LcaRmq(const vector<vector<int>>& g = {}, int root = 1) {
        int n = ssize(g) - 1;
        if (n <= 0) return;
        assert(1 <= root && root <= n);
        if (n > INT32_MAX) throw length_error("LcaRmq");
        in.resize(n + 1);
        mask.resize(n + 1);
        up.resize(n + 1);
        // 左边存 DFS 序，右边作栈，mask 暂存父亲。
        up[n] = root;
        for (int i = 1, k = n; i <= n; ++i) {
            int u = up[k++];
            up[i] = u;
            in[u] = i;
            for (int v : g[u])
                if (v != mask[u]) {
                    mask[v] = u;
                    up[--k] = v;
                }
        }
        build();
    }
    explicit LcaRmq(const auto& h)
        : in(h.in.begin(), h.in.end()), mask(h.parent.begin(), h.parent.end()),
          up(h.rev.begin(), h.rev.end()) {
        if (h.n > INT32_MAX) throw length_error("LcaRmq");
        build();
    }
    void build() {
        label = in;
        for (int u : views::reverse(up)) {
            int p = mask[u];
            if (p && low(label[p]) < low(label[u])) label[p] = label[u];
        }
        // 逆序号表改存所在同标链的链顶之父。
        for (auto& x : up) {
            int u = x, p = mask[u];
            mask[u] = mask[p] | low(label[u]);
            x = label[u] == label[p] ? up[in[p]] : p;
        }
    }
    int lca(int u, int v) const {
        unsigned d = bit_floor((label[u] ^ label[v]) | 1u);
        unsigned h = low(mask[u] & mask[v] & -d);
        auto lift = [&](unsigned x) {
            unsigned k = bit_floor(mask[x] & (h - 1));
            return k ? up[(label[x] & -k) | k] : x;
        };
        u = lift(u);
        v = lift(v);
        return in[u] < in[v] ? u : v;
    }
};

signed main() {
    vector<vector<int>> g{{}, {2}, {1}};
    LcaRmq rmq(g);
    cout << rmq.lca(2, 1);
}
```

<a id="a72"></a>

### 02.03　稠密图 Prim

[`tree/prim.hpp`](algo/tree/prim.hpp) · 24 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求无向稠密图最小生成树权值。
- **复杂度**　时间 O(n²)，额外空间 O(n)。
- **限制**　对称矩阵从 1 开始，无边用 LLONG_MAX，重边取最小值。可有负边。
- **接口**　prim(g) 返回 optional&lt;i128&gt;，不连通时无值，空图权值为 0。
- **思路**　每次只看未选点，用上一轮胜者松弛的同时挑出下一点。胜者所在槽由末项补上，点号和费用一起搬。
- **推导**　每个外点只需与最后加入的点比较一次。更新该点后立即参加本轮最小值比较，恰访问 n(n−1)/2 个外点。无边用 LLONG_MAX，若本轮一个点也没选中则图不连通。
- **测试**　[tree_mst](tests/tree_mst.cpp)

```cpp
inline optional<i128> prim(const vector<vector<int>>& g) {
    int n = ssize(g) - 1, u = 1;
    vector<pair<int, int>> a(n + 1);
    for (int i = 2; i <= n; ++i) a[i] = {i, LLONG_MAX};
    i128 sum = 0;
    for (int k = n; k > 1; --k) {
        int p = 0, w = LLONG_MAX;
        for (int i = 2; i <= k; ++i) {
            auto& [v, d] = a[i];
            d = min(d, g[u][v]);
            if (d < w) p = i, w = d;
        }
        if (!p) return nullopt;
        sum += w;
        u = a[p].first;
        a[p] = a[k];
    }
    return sum;
}

signed main() {
    auto cost = prim({{}, {0, 0, -2}, {0, -2, 0}});
    assert(cost && *cost == -2);
}
```

<a id="a73"></a>

### 02.04　Kruskal 重构森林

[`tree/kruskal_tree.hpp`](algo/tree/kruskal_tree.hpp) · 105 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　查询瓶颈值及满足边权或点权阈值的连通块，支持升序与降序。
- **复杂度**　建树时间边权 O(n + m log(m+1))，点权 O(n log(n+1) + m α(n+1))。查询 O(log n)。空间 O(n)，另计传入的边表。
- **限制**　无向图。边列表按 (u,v,w) 给出，点权数组从 1 开始。h.root 是额外的总根，边权版叶子权值记 0。
- **接口**　KruskalTree(n,edges,desc) 或 KruskalTree(g,values,desc)。令 p=lca(u,v)。断开时 p=0，否则瓶颈值为 weight[p]。component(u,x,strict) 找 &lt;= x 的连通块根，降序改为 &gt;=，严格模式去等号，不可用返回 0。
- **思路**　边权合并建虚点，点权合并用新激活点。并查集暂借 rev，合并时顺手选重儿子。逆序分配子树区间 [h.in,h.out]，沿重链二分。
- **推导**　必须区分并查集代表和重构根。前者按大小合并，后者才挂到新点下。点权在同一步可能多次遇到新点本身，不能把它挂到自己下面。
- **测试**　[tree_mst](tests/tree_mst.cpp)
- **整题**　[tree_journey](examples/tree_journey.cpp) · [tree_werewolf](examples/tree_werewolf.cpp)

```cpp
struct KruskalTree {
    struct Paths {
        int n, root;
        vector<int> parent, in, out, rev, top;
        explicit Paths(int m) : parent(m), in(m, 1), out(m), rev(m), top(m) { in[0] = 0; }
        // 建树时 rev 兼作并查集。0 未激活，负值的相反数是分量的重构根。
        int find(int u) { return rev[u] < 0 ? u : rev[u] = find(rev[u]); }
        void link(int p, int x) {
            if (x == p) return;
            parent[x] = p;
            in[p] += in[x];
            if (in[x] > in[top[p]]) swap(x, top[p]);
            // 换下来的轻儿子，先记它和之前轻儿子的总长。
            out[x] = in[p] - 1 - in[top[p]];
        }
        bool join(int u, int v, int p) {
            if ((u = find(u)) == (v = find(v))) return false;
            if (in[-rev[u]] < in[-rev[v]]) swap(u, v);
            link(p, -rev[u]);
            link(p, -rev[v]);
            rev[u] = -p;
            rev[v] = u;
            return true;
        }
        void finish(int r, const vector<int>& order = {}) {
            n = root = r;
            for (int i = 1; i < r; ++i)
                if (rev[i] < 0) link(r, -rev[i]);
            in[r] = 1;
            out[r] = top[r] = rev[1] = r;
            // 逆合并序，父区间已知。重儿子接左端，轻儿子从右向左排。
            for (int i = r - 1; i; --i) {
                int u = order.empty() ? i : order[i - 1], p = parent[u], s = in[u];
                top[u] = out[u] ? u : top[p];
                in[u] = out[u] ? out[p] - out[u] + 1 : in[p] + 1;
                out[u] = in[u] + s - 1;
                rev[in[u]] = u;
            }
            for (auto a : {&parent, &in, &out, &rev, &top}) a->resize(r + 1);
        }
        bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
        int highest_ancestor(int u, auto ok) const {
            if (!ok(u)) return 0;
            while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
            return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                    [&](int x) { return !ok(x); });
        }
        int lca(int u, int v) const {
            while (top[u] != top[v]) {
                if (in[u] < in[v]) swap(u, v);
                u = parent[top[u]];
            }
            return in[u] < in[v] ? u : v;
        }
    };
    int n;
    bool descending, vertex;
    vector<int> weight;
    Paths h;
    int key(int x) const { return descending ? ~x : x; }
    KruskalTree(int n, vector<array<int, 3>> edges, bool desc = false)
        : n(n), descending(desc), vertex(false),
          weight(n + min<int>(n, ssize(edges)) + 2), h(weight.size()) {
        int r = n + 1;
        ranges::sort(edges, {}, [&](auto e) { return key(e[2]); });
        for (int u = 1; u <= n; ++u) h.rev[u] = -u;
        for (auto [u, v, w] : edges)
            if (h.join(u, v, r)) weight[r++] = w;
        h.finish(r);
        weight.resize(r + 1);
    }
    KruskalTree(const vector<vector<int>>& g, const vector<int>& values,
                bool desc = false)
        : n(max<int>(0, ssize(values) - 1)), descending(desc), vertex(true),
          weight(n + 2), h(n + 2) {
        span order(weight.data(), n);
        iota(order.begin(), order.end(), 1LL);
        if (n && !is_sorted(values.begin() + 1, values.end()))
            ranges::sort(order, {}, [&](int u) { return values[u]; });
        if (desc) reverse(order.begin(), order.end());
        for (int u : order) {
            h.rev[u] = -u;
            for (int v : g[u])
                if (h.rev[v]) h.join(u, v, u);
        }
        h.finish(n + 1, weight);
        copy(values.begin(), values.end(), weight.begin());
    }
    int lca(int u, int v) const {
        int p = h.lca(u, v);
        return p == h.root ? 0 : p;
    }
    int component(int u, int limit, bool strict = false) const {
        return h.highest_ancestor(u, [&](int x) {
            return x != h.root && ((!vertex && x <= n) || key(weight[x]) < key(limit) ||
                                   (!strict && weight[x] == limit));
        });
    }
};

signed main() {
    KruskalTree t(2, {{1, 2, 7}});
    int p = t.component(1, 7);
    assert(p == t.lca(1, 2) && t.weight[p] == 7);
}
```

<a id="a74"></a>

### 02.05　Borůvka 最小生成树

[`tree/boruvka.hpp`](algo/tree/boruvka.hpp) · 39 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从各连通块同时挑最轻边，适合把找边过程替换为专门的数据结构。
- **复杂度**　时间 O((n+m) log(n+1))，额外空间 O(n)。
- **限制**　无向边列表按 (u,v,w) 给出，允许负权、重边和自环。
- **接口**　boruvka(n,edges) 返回 optional&lt;i128&gt;，不连通时无值，空图权值为 0。
- **思路**　同权统一取最后一条。互选的两端只付一次，给其中一个写负的新块号，沿指针压平。块数减半，下轮借权值表的后半放邻块。
- **推导**　以 (权值,−读入序) 比较边，沿指针不增，故环只能是同一条边互选。LLONG_MAX 作空邻号，权值相等也要覆盖。每轮清掉的 k 个权值槽足以放下轮的两张表。
- **测试**　[tree_mst](tests/tree_mst.cpp)
- **整题**　[tree_mst](examples/tree_mst.cpp)

```cpp
inline optional<i128> boruvka(int n, const vector<array<int, 3>>& edges) {
    if (ssize(edges) < n - 1) return nullopt;
    vector<int> p(n + 1, LLONG_MAX), w = p;
    i128 sum = 0;
    for (int k = n; k > 1;) {
        // 首轮用 p 作邻块。每轮清掉的 k 个权值槽，正好容纳下轮两表。
        int* to = k == n ? p.data() : w.data() + k;
        for (auto [u, v, x] : edges) {
            if (k < n) u = -p[u], v = -p[v];
            if (u == v) continue;
            if (x <= w[u]) to[u] = v, w[u] = x;
            if (x <= w[v]) to[v] = u, w[v] = x;
        }
        int m = 0;
        for (int i = 1; i <= k; i++) {
            int v = to[i], x = exchange(w[i], LLONG_MAX);
            if (v == LLONG_MAX) return nullopt;
            if (to[v] == i)
                to[i] = --m;
            else
                sum += x;
        }
        if (m == -1) break;
        for (int i = 1; i <= k; i++) {
            int u = i, v = i;
            while (to[u] > 0) u = to[u];
            while (to[v] > 0) v = exchange(to[v], to[u]);
        }
        if (k < n)
            for (int i = 1; i <= n; i++) p[i] = to[-p[i]];
        k = -m;
    }
    return sum;
}

signed main() {
    auto cost = boruvka(2, {{1, 2, 5}});
    assert(cost && *cost == 5);
}
```

<a id="a75"></a>

### 02.06　点分治统计距离点对

[`tree/centroid_pairs.hpp`](algo/tree/centroid_pairs.hpp) · 87 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计树上路径权值和不超过上界的无序异点对数。
- **复杂度**　固定字长下时间 O(n log(n+1))，额外空间 O(n)。
- **限制**　双向加权树，边可负，n≤UINT32_MAX。路径权用 i128，点对数可存入 int。
- **接口**　centroid_pairs(g,limit) 返回数量，limit 为有符号 64 位。若用边表，另抄 weighted_graph(n,edges,true) 建图。
- **思路**　首轮任选 1，收集各支距离时同时找出下轮重心。距离只排一次，两端能配时直接扣掉同支人数。大块按相对最小距离的偏移做基数排序。
- **推导**　同支的两条根路不构成简单路径，留到下一轮。逆序累加每支大小时，第一个子树达到该支一半的点，其各儿子都较小，外部至多一半，就是该支重心。路径差抵消公共前缀后至多 n−1 条边，乘 2³² 再加点号仍可表。
- **测试**　[tree_virtual](tests/tree_virtual.cpp)
- **整题**　[tree_pairs](examples/tree_pairs.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

inline int centroid_pairs(const WeightedGraph& g, int limit) {
    int n = ssize(g) - 1, ans = 0;
    if (n < 2) return 0;
    if (n > UINT32_MAX) throw length_error("centroid_pairs");
    // 高位为距离。低 32 位先记点号，逆序累加子树大小时改为分支号。
    constexpr i128 B = 1LL << 32;
    vector<uint32_t> p(n + 1), sz(n + 1);
    vector<int> todo{1};
    vector<i128> a, b;
    while (!todo.empty()) {
        int c = todo.back();
        todo.pop_back();
        p[c] = c; // 已分治的点以自己为父。
        i128 lo = 0, hi = 0;
        int pairs = 0;
        a.assign(1, c);
        for (auto [v, w, id] : g[c])
            if (p[v] != v) {
                int l = a.size();
                p[v] = c;
                a.push_back(w * B + v);
                for (int i = l; i < ssize(a); ++i) {
                    int u = (uint32_t)a[i];
                    i128 d = a[i] - u;
                    lo = min(lo, d);
                    hi = max(hi, d);
                    sz[u] = 1;
                    for (auto [x, y, k] : g[u])
                        if (p[x] != x && x != p[u]) {
                            p[x] = u;
                            a.push_back(d + y * B + x);
                        }
                }
                int m = ssize(a) - l, next = 0;
                for (int i = ssize(a) - 1; i > l; --i) {
                    int u = (uint32_t)a[i];
                    a[i] += v - u;
                    if (!next && 2LL * sz[u] >= m) next = u;
                    sz[p[u]] += sz[u];
                }
                pairs += l * m;
                if (m > 1) todo.push_back(next ? next : v);
            }
        sz[c] = 1;
        if ((lo >> 32) * 2 > limit) continue;
        if ((hi >> 32) * 2 <= limit) {
            ans += pairs;
            continue;
        }
        if (a.size() < 512)
            ranges::sort(a);
        else {
            b.resize(a.size());
            for (int k = 32; k < 128 && ((hi - lo) >> k); k += 10) {
                int count[1024]{};
                auto digit = [&](i128 x) { return ((x - lo) >> k) & 1023; };
                for (i128 x : a) ++count[digit(x)];
                partial_sum(count, count + 1024, count);
                for (i128 x : views::reverse(a)) b[--count[digit(x)]] = x;
                a.swap(b);
            }
        }
        // sz 现在是各分支在窗口内的剩余人数。
        for (int l = 0, r = ssize(a) - 1; l < r;) {
            if ((a[l] >> 32) + (a[r] >> 32) > limit)
                --sz[(uint32_t)a[r--]];
            else {
                ans += r - l + 1 - sz[(uint32_t)a[l]]--;
                ++l;
            }
        }
    }
    return ans;
}

signed main() {
    WeightedGraph g(3);
    g[1].push_back({2,5});
    g[2].push_back({1,5});
    cout << centroid_pairs(g,5);
}
```

<a id="a76"></a>

### 02.07　树上启发式合并

[`tree/subtree_modes.hpp`](algo/tree/subtree_modes.hpp) · 121 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求每个节点的子树中出现次数最多的所有颜色编号之和。
- **复杂度**　时间 O(n log(n+1))，额外空间 O(n)。
- **限制**　颜色数组长 n+1，可为负数。子树含自身，各并列众数只加一次。
- **接口**　subtree_modes(h,color) 返回从 1 开始的 vector&lt;i128&gt;，h 为 Hld。
- **思路**　逆 DFS 序沿重链向上合并，只补自己与轻子树。到链头将最大频数设为新零点，省去回扫清空。颜色超出 [0,n] 时先分桶，只排序有冲突的项。
- **推导**　直接下标够用时读原颜色，否则相同颜色共用一个代表点。先借答案槽放每桶首个代表，把冲突点存进频数表开头排序。残留的点号都不超过 n，故第一条链从 n 开始计频。其后到达链头时只需改起算值。
- **测试**　[tree](tests/tree.cpp)

```cpp
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

inline vector<i128> subtree_modes(const Hld& h, const vector<int>& color) {
    vector<int> id;
    vector<int> freq(h.n + 1);
    vector<i128> ans(h.n + 1);
    if (ranges::any_of(color, [&](int x) { return x < 0 || x > h.n; })) {
        id.resize(h.n + 1);
        // 借 ans 暂存每个桶的首个代表，只排序冲突项。
        int m = 0, mod = (h.n - 1) | 1;
        for (int u = 1; u <= h.n; ++u) {
            auto& p = ans[1 + (u64)color[u] % mod];
            if (!p) p = u;
            if (color[p] == color[u])
                id[u] = p;
            else
                freq[m++] = u;
        }
        auto a = freq | views::take(m);
        ranges::sort(a, {}, [&](int u) { return color[u]; });
        int p = 0;
        for (int u : a) {
            if (color[p] != color[u]) p = u;
            id[u] = p;
        }
    }
    const auto& a = id.empty() ? color : id;
    int base = h.n, best = base;
    i128 sum = 0;
    auto add = [&](int u) {
        int& f = freq[a[u]];
        f = max(f, base) + 1;
        if (f > best) best = f, sum = 0;
        if (f == best) sum += color[u];
    };
    for (int i = h.n; i; --i) {
        int u = h.rev[i];
        add(u);
        for (int j = i + h.size[h.heavy[u]] + 1; j <= h.out[u]; ++j) add(h.rev[j]);
        ans[u] = sum;
        // 新链从历史最大值开始计数，所有旧颜色都视为零次。
        if (u == h.top[u]) base = best;
    }
    return ans;
}

signed main() {
    Hld h({{}, {2}, {1}});
    auto sums = subtree_modes(h, {0, 4, -2});
    assert(sums[1] == 2 && sums[2] == -2);
}
```

<a id="a77"></a>

### 02.08　虚树

[`tree/virtual_tree.hpp`](algo/tree/virtual_tree.hpp) · 117 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　用少量关键点和必要祖先压缩原树，便于多次独立查询。
- **复杂度**　对 k 个关键点，时间 O(k log(k+1) + k log n)，额外空间 O(k+1)。
- **限制**　先建 Hld。keys 与 id 无占位，重复键分别占一项，局部编号相同。node 与 parent 从 1 起。自动加入根和必要的 LCA。空树无节点。
- **接口**　VirtualTree t(h,keys) 的 node[i] 为原编号，parent[i] 为局部父编号，id[j] 为 keys[j] 的局部编号。index(h,u) 二分返回局部编号或 0。
- **思路**　按逆 DFS 序扫描关键点，弹出已闭合的子树。反转出栈序后沿局部父链回退到最近祖先。局部编号从 1 开始。
- **推导**　逆 DFS 序中，一点的严格后代都已处理。遇到下个不同的点，栈中低于二者 LCA 的点逐个出栈，当前点最先弹出。此时已知它在逆序中的位置，重复键共用此位置。分叉一定有两棵相邻的含键子树，交界的两个键使它入栈。
- **测试**　[tree_virtual](tests/tree_virtual.cpp)

```cpp
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

struct VirtualTree {
    vector<int> node{0}, parent{0}, id;
    VirtualTree(const Hld& h, const vector<int>& keys) : id(keys.size()) {
        if (!h.n) return;
        vector<pair<int, int>> a(keys.size() + 1);
        a.back() = {1, -1};
        for (int i = 0; i < ssize(keys); ++i) a[i] = {h.in[keys[i]], i};
        ranges::sort(a, greater{}, &pair<int, int>::first);
        node.reserve(2 * a.size());
        parent.reserve(2 * a.size());
        // 先借 parent 作栈。下一个不同的键必在当前子树之外。
        parent.push_back(h.root);
        for (auto [x, i] : a) {
            int u = h.rev[x], v = h.lca(parent.back(), u);
            while (h.in[parent.back()] > h.in[v]) {
                node.push_back(parent.back());
                parent.pop_back();
            }
            if (parent.back() != v) parent.push_back(v);
            if (u != v) parent.push_back(u);
            if (i >= 0) id[i] = node.size();
        }
        node.push_back(h.root);
        reverse(node.begin() + 1, node.end());
        parent[1] = 0;
        for (int i = 2; i < ssize(node); ++i) {
            int p = i - 1;
            while (!h.is_ancestor(node[p], node[i])) p = parent[p];
            parent.push_back(p);
        }
        for (int& i : id) i = node.size() - i;
    }
    int index(const Hld& h, int u) const {
        auto p = lower_bound(node.begin() + 1, node.end(), h.in[u],
                             [&](int v, int x) { return h.in[v] < x; });
        return p != node.end() && *p == u ? p - node.begin() : 0;
    }
};

signed main() {
    Hld h({{}, {2}, {1}});
    VirtualTree t(h, {2, 2});
    int i = t.index(h, 2);
    assert(i == t.id[0] && i == t.id[1]);
}
```

<a id="a78"></a>

### 02.09　虚树最小割

[`tree/virtual_cut.hpp`](algo/tree/virtual_cut.hpp) · 105 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在带权树上以最小费用切断根与所有关键点的连接。
- **复杂度**　对 k 个关键点，时间 O(k log(k+1) + k log n)，额外空间 O(k+1)。
- **限制**　边权非负，keys 无占位，可重复。cost[u] 为根到 u 的路径上最小边权，根槽任意。
- **接口**　virtual_cut(h,cost,keys) 返回 i128，根为关键点则返回 -1，空集为 0。
- **思路**　跳过已有关键祖先的点，遇到新分叉时按根路最小费用合并左侧分支。根的费用不参与截断。
- **推导**　栈底至栈顶的费用严格递减。较小的上界只能在当前分叉以下。上界相同可合并，因为非负时 min(c,a+min(c,b)) 等于 min(c,a+b)。加法先升到 i128，截断后才能存回单字。根无上界。
- **测试**　[tree_virtual](tests/tree_virtual.cpp)
- **整题**　[tree_cut](examples/tree_cut.cpp)

```cpp
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

inline i128 virtual_cut(const Hld& h, const vector<int>& cost, vector<int> keys) {
    if (keys.empty()) return 0;
    for (int& u : keys) u = h.in[u];
    ranges::sort(keys);
    int last = h.rev[keys.front()];
    if (last == h.root) return -1;
    vector<pair<int, int>> st;
    i128 ans = 0;
    for (int i = 1; i <= ssize(keys); ++i) {
        int u = i == ssize(keys) ? h.root : h.rev[keys[i]];
        if (h.is_ancestor(last, u)) continue;
        int v = h.lca(last, u);
        int sum = cost[last];
        // 从根到叶，切断费用上界单调不增，同上界可以一起结算。
        while (!st.empty() && (v == h.root || st.back().first <= cost[v])) {
            auto [cap, w] = st.back();
            st.pop_back();
            sum = min<i128>(cap, (i128)w + sum);
        }
        if (v == h.root)
            ans += sum;
        else
            st.emplace_back(cost[v], sum);
        last = u;
    }
    return ans;
}

signed main() {
    Hld h({{}, {2}, {1}});
    auto cost = virtual_cut(h, {0, 0, 7}, {2});
    assert(cost == 7);
}
```

<a id="a79"></a>

### 02.10　虚树多源染色

[`tree/virtual_colors.hpp`](algo/tree/virtual_colors.hpp) · 142 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　每轮按编号依次扩张各颜色，查询指定节点最终颜色。
- **复杂度**　起点和目标共 k 个，时间 O(k log(k+1) + k log n)，额外空间 O(k+1)。
- **限制**　无权树。起点互异、速度为正，不得穿过异色节点。输入输出列表均无占位，第 i 项起点的颜色为 i+1，目标可重复。
- **接口**　virtual_colors(h,starts,targets) 输入 (点,速度) 列表和目标点列表，依序返回颜色，无源返回 0。
- **思路**　起点和目标一起建虚树。逆序上传子树胜者，正序补父亲的胜者。用总路程算到达轮次，同轮编号小者抢先。
- **推导**　不同侧的颜色必须先占领分叉点才能进入另一支。压缩边内没有其他入口，若传播在边内受阻，阻击者已先占了另一端。故子树只需上传胜者，向下只补来自父亲的胜者。距离要累计到原起点，不能逐边取整。
- **测试**　[tree_virtual](tests/tree_virtual.cpp)
- **整题**　[tree_colors](examples/tree_colors.cpp)

```cpp
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

struct VirtualTree {
    vector<int> node{0}, parent{0}, id;
    VirtualTree(const Hld& h, const vector<int>& keys) : id(keys.size()) {
        if (!h.n) return;
        vector<pair<int, int>> a(keys.size() + 1);
        a.back() = {1, -1};
        for (int i = 0; i < ssize(keys); ++i) a[i] = {h.in[keys[i]], i};
        ranges::sort(a, greater{}, &pair<int, int>::first);
        node.reserve(2 * a.size());
        parent.reserve(2 * a.size());
        // 先借 parent 作栈。下一个不同的键必在当前子树之外。
        parent.push_back(h.root);
        for (auto [x, i] : a) {
            int u = h.rev[x], v = h.lca(parent.back(), u);
            while (h.in[parent.back()] > h.in[v]) {
                node.push_back(parent.back());
                parent.pop_back();
            }
            if (parent.back() != v) parent.push_back(v);
            if (u != v) parent.push_back(u);
            if (i >= 0) id[i] = node.size();
        }
        node.push_back(h.root);
        reverse(node.begin() + 1, node.end());
        parent[1] = 0;
        for (int i = 2; i < ssize(node); ++i) {
            int p = i - 1;
            while (!h.is_ancestor(node[p], node[i])) p = parent[p];
            parent.push_back(p);
        }
        for (int& i : id) i = node.size() - i;
    }
    int index(const Hld& h, int u) const {
        auto p = lower_bound(node.begin() + 1, node.end(), h.in[u],
                             [&](int v, int x) { return h.in[v] < x; });
        return p != node.end() && *p == u ? p - node.begin() : 0;
    }
};

inline vector<int> virtual_colors(const Hld& h, const vector<array<int, 2>>& starts,
                                  const vector<int>& targets) {
    vector<int> keys;
    keys.reserve(targets.size() + starts.size());
    keys.insert(keys.end(), targets.begin(), targets.end());
    for (auto [u, w] : starts) keys.push_back(u);
    VirtualTree t(h, keys);
    int n = t.node.size();
    using State = array<int, 3>;
    vector<State> a(n, {LLONG_MAX, 0, 0});
    for (int i = 0; i < ssize(starts); ++i) a[t.id[targets.size() + i]] = {0, i + 1, 0};
    for (int& u : t.node) u = h.depth[u];
    auto send = [&](int u, int v) {
        auto [r, c, d] = a[u];
        if (!c || a[v][1] == c || !a[v][0]) return;
        d += abs(t.node[u] - t.node[v]);
        a[v] = min(a[v], State{(d - 1) / starts[c - 1][1] + 1, c, d});
    };
    // 外面来的颜色必须先经过本点。先比较子树内，再补父亲的胜者。
    for (int i = n - 1; i > 1; --i) send(i, t.parent[i]);
    for (int i = 2; i < n; ++i) send(t.parent[i], i);
    t.id.resize(targets.size());
    for (int& i : t.id) i = a[i][1];
    return move(t.id);
}

signed main() {
    Hld h({{}, {2}, {1}});
    auto ids = virtual_colors(h, {{1, 2}}, {2});
    assert(ids.size() == 1 && ids[0] == 1);
}
```

<a id="a80"></a>

### 02.11　大根笛卡尔树

[`tree/cartesian_tree.hpp`](algo/tree/cartesian_tree.hpp) · 22 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　构建中序等于原数组下标顺序，子树根取区间最大值的二叉树。
- **复杂度**　时间 O(n)，除输出外空间 O(1)。
- **限制**　数组从 1 开始，最大值相同时取最左下标。
- **接口**　CartesianTree(a) 提供 root、left、right，空节点和空树根为 0。
- **思路**　第 i 轮栈顶必为 i−1。借尚未确定的右儿子记录前驱，弹出时接回真正的右儿子，较小的整段接到 i 左边。
- **推导**　栈从底到顶是当前树的右链。小于新值的连续栈顶弹出时，先弹出的子树成为后弹出点的右儿子。相等不弹，保留最左最大值。最后按相同操作还原余下右链。
- **测试**　[tree](tests/tree.cpp)

```cpp
struct CartesianTree {
    int root = 0;
    vector<int> left, right;
    explicit CartesianTree(const vector<int>& a) : left(a.size()), right(a.size()) {
        // 栈中的 right 暂存前驱，弹出时接回真正的右儿子。
        auto pop = [&](int p, int& child) {
            return exchange(right[p], exchange(child, p));
        };
        for (int i = 1; i < ssize(a); ++i) {
            int p = i - 1;
            while (p && a[p] < a[i]) p = pop(p, left[i]);
            right[i] = p;
        }
        for (int p = ssize(a) - 1; p > 0;) p = pop(p, root);
    }
};

signed main() {
    CartesianTree t({0, 5, 5, 7});
    int root = t.root;
    assert(root == 3 && t.left[root] == 1);
}
```

<a id="a81"></a>

### 02.12　树哈希与换根

[`tree/tree_hash.hpp`](algo/tree/tree_hash.hpp) · 61 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　比较无序有根树形状，并统计每种选根方式下的不同构子树数。
- **复杂度**　构建时间 O(n)，统计期望时间 O(n)，最坏 O(n²)，空间 O(n)。
- **限制**　无向树，固定以 1 为初始根。64 位随机哈希存在碰撞，同一进程共用映射。
- **接口**　TreeHash(g) 的 sub[u] 为子树哈希，all[u] 为以 u 为根的整树哈希。distinct_subtrees()[u] 统计该根下各子树的无序有根形状数，含整树。
- **思路**　换根时减去子树贡献再混合。按每条边的小侧形状分组。逆序累计大小、就地转为答案差分，正序还原所有根。
- **推导**　同形的较小侧大小相等，必互不相交。先按根为 1 计数，换根到某个重复小侧里就去掉它的一次重复。含根的小侧与其余同形小侧不交，倒序到它时，同类一定已在大侧的后代中处理。
- **测试**　[tree](tests/tree.cpp)
- **整题**　[tree_best_root](examples/tree_best_root.cpp) · [tree_extra_leaf](examples/tree_extra_leaf.cpp)

```cpp
struct TreeHash {
    vector<int> parent, order;
    vector<u64> sub, all;
    static u64 mix(u64 x) {
        static const u64 seed = chrono::steady_clock::now().time_since_epoch().count();
        x += seed;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    explicit TreeHash(const vector<vector<int>>& g)
        : parent(max<size_t>(1, g.size())), sub(parent.size(), 1), all(parent.size()) {
        if (g.size() <= 1) return;
        order.reserve(g.size() - 1);
        order.push_back(1);
        for (int i = 0; i < ssize(order); ++i) {
            int u = order[i];
            for (int v : g[u])
                if (v != parent[u]) parent[v] = u, order.push_back(v);
        }
        for (int u : views::reverse(order))
            if (parent[u]) sub[parent[u]] += all[u] = mix(sub[u]);
        for (int u : order) {
            int p = parent[u];
            all[u] = sub[u] + (p ? mix(all[p] - all[u]) : 0);
        }
    }
    vector<int> distinct_subtrees() const {
        int n = order.size();
        if (!n) return {0};
        vector<int> a(n + 1, 1);
        a[0] = 0;
        int mask = bit_ceil(2ULL * n) - 1;
        vector<int> id(mask + 1);
        for (int u : views::reverse(order))
            if (int p = parent[u]) {
                a[p] += a[u];
                bool up = a[u] > n / 2;
                u64 h = up ? all[p] - mix(sub[u]) : sub[u];
                int j = h & mask;
                while (id[j] && sub[id[j]] != h) j = (j + 1) & mask;
                int& v = id[j];
                // 同形小侧互不相交。若当前小侧含根，同类必在后代，已全部处理。
                a[u] = 0;
                if (v) {
                    a[v] = 1;
                    a[u] = up ? -1 : 1;
                    a[1] -= !up;
                } else if (!up)
                    v = u;
            }
        for (int u : order) a[u] += a[parent[u]];
        return a;
    }
};

signed main() {
    TreeHash t({{}, {2}, {1}});
    auto counts = t.distinct_subtrees();
    assert(counts[1] == 2 && counts[2] == 2);
}
```

<a id="graph"></a>

## 图论

<a id="a82"></a>

### 03.01　拓扑排序与字典序

[`graph/topological_sort.hpp`](algo/graph/topological_sort.hpp) · 52 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求有向图的一种拓扑序，或按指定规则打破平局。
- **复杂度**　Any 时间 O(n+m)，其他模式 O(m+n log(n+1))，额外空间 O(n)。
- **限制**　邻接表从 1 开始，允许重边。有环时无解。
- **接口**　topological_sort(g,mode) 返回可空的点序列。TopologicalOrder 可选 Any、Smallest、Largest 或 Early。
- **思路**　正向取入度零的点。Early 从末尾选最大汇点。每点只等待第一个未删后继，收到删除通知再接着扫邻接表。
- **推导**　Early 让点 1 的位置最早，再让点 2 最早，依此类推。只含边 3→1 时最小字典序为 2,3,1，Early 则为 3,1,2。任何位置更靠前的最大汇点都能后移到末尾，使原末尾的较小汇点提前。
- **测试**　[graph_directed](tests/graph_directed.cpp) · [graph_walks](tests/graph_walks.cpp)

```cpp
enum class TopologicalOrder { Any, Smallest, Largest, Early };

// Early 从右到左选最大汇点。每个点只挂在首个还未删除的后继上。
inline optional<vector<int>>
topological_sort(const vector<vector<int>>& g,
                 TopologicalOrder mode = TopologicalOrder::Any) {
    using Order = TopologicalOrder;
    int n = max<int>(0, ssize(g) - 1), k = 0, sign = mode == Order::Smallest ? -1 : 1;
    bool early = mode == Order::Early, any = mode == Order::Any;
    vector<int> d(n + 1), ans(n), head(early ? n + 1 : 0), next(head.size());
    priority_queue<int> q;
    auto put = [&](int u) {
        if (early) {
            int& i = d[u];
            while (i < ssize(g[u]) && d[g[u][i]] < 0) ++i;
            if (i < ssize(g[u])) {
                next[u] = exchange(head[g[u][i]], u);
                return;
            }
        }
        if (any)
            ans[k++] = u;
        else
            q.push(sign * u);
    };
    if (!early)
        for (int u = 1; u <= n; ++u)
            for (int v : g[u]) ++d[v];
    for (int u = 1; u <= n; ++u)
        if (!d[u]) put(u);
    for (int i = 0; i < n; ++i) {
        int pos = early ? n - 1 - i : i;
        if (!any) {
            if (q.empty()) return nullopt;
            ans[pos] = sign * q.top();
            q.pop();
        } else if (i == k)
            return nullopt;
        int u = ans[pos];
        if (early) {
            d[u] = -1;
            while (head[u]) put(exchange(head[u], next[head[u]]));
        } else
            for (int v : g[u])
                if (!--d[v]) put(v);
    }
    return ans;
}

signed main() {
    auto order = topological_sort({{}, {2}, {}}, TopologicalOrder::Smallest);
}
```

<a id="a83"></a>

### 03.02　带权邻接表

[`graph/weighted_arc.hpp`](algo/graph/weighted_arc.hpp) · 10 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　存储边权及可选的原边编号。
- **复杂度**　共 m 条弧，存储 O(n+m)，追加一条弧均摊 O(1)。
- **限制**　点号从 1 开始。graph_inf 为 LLONG_MAX，作为距离时保留此值表示不可达。
- **接口**　WeightedGraph g(n+1) 的 g[u] 存出边，每条 WeightedArc 含 to、weight、id。
- **思路**　手写邻接表直接 push_back。只要距离时可省略 id，默认 0。
- **测试**　[graph_floyd](tests/graph_floyd.cpp) · [graph_weight](tests/graph_weight.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

signed main() {
    WeightedGraph g(3);
    g[1].push_back({2, 7});
}
```

<a id="a84"></a>

### 03.03　边表转带权图

[`graph/weighted_graph.hpp`](algo/graph/weighted_graph.hpp) · 27 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从边表构造带权邻接表。
- **复杂度**　时间和空间 O(n+m)。
- **限制**　顶点编号 1 到 n，输入边列表无占位。
- **接口**　weighted_graph(n,edges,undirected) 默认有向。WeightedGraph 的弧含 to、weight、id，手工加边时 id 默认 0。
- **思路**　先数出度并逐行预留，再按输入顺序添加。edges[i] 的编号为 i+1，无向边两条弧共用编号，自环也加入两次。
- **测试**　[graph_paths](tests/graph_paths.cpp) · [graph_signed_extreme](tests/graph_signed_extreme.cpp) · [graph_weight](tests/graph_weight.cpp) · [tree_virtual](tests/tree_virtual.cpp)
- **整题**　[graph_shortest_tree](examples/graph_shortest_tree.cpp) · [tree_pairs](examples/tree_pairs.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

// 无向边两条弧共用输入编号。
inline WeightedGraph weighted_graph(int n, const vector<array<int, 3>>& edges,
                                    bool undirected = false) {
    WeightedGraph g(n + 1);
    vector<int> deg(n + 1);
    for (auto [u, v, w] : edges) {
        ++deg[u];
        if (undirected) ++deg[v];
    }
    for (int u = 1; u <= n; ++u) g[u].reserve(deg[u]);
    int id = 0;
    for (auto [u, v, w] : edges) {
        g[u].emplace_back(v, w, ++id);
        if (undirected) g[v].emplace_back(u, w, id);
    }
    return g;
}

signed main() {
    auto g = weighted_graph(2, {{1, 2, 7}}, true);
}
```

<a id="a85"></a>

### 03.04　邻接矩阵 Dijkstra

[`graph/dense_dijkstra.hpp`](algo/graph/dense_dijkstra.hpp) · 23 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求非负稠密图的单源最短距离。
- **复杂度**　时间 O(n²)，含答案共 O(n)，除答案外 O(1)。
- **限制**　矩阵从 1 起，边权非负，LLONG_MAX 表示无边。有限距离须小于该值。
- **接口**　dense_dijkstra(matrix,s) 返回距离数组，不可达记 LLONG_MAX。
- **思路**　一次扫完当前行时同时选出下一个点，用符号位标已确定。用 u64 比较两非负数之和，最后去掉所有标记。
- **测试**　[graph_paths](tests/graph_paths.cpp) · [graph_weight](tests/graph_weight.cpp)

```cpp
inline vector<int> dense_dijkstra(const vector<vector<int>>& g, int s) {
    int n = ssize(g) - 1;
    vector<int> d(n + 1, LLONG_MAX);
    if (n <= 0) return d;
    d[s] = 0;
    while (s) {
        auto& row = g[s];
        u64 x = d[s], best = LLONG_MAX;
        d[s] |= LLONG_MIN;
        s = 0;
        for (int v = 1; v <= n; ++v)
            if (d[v] >= 0) {
                d[v] = min<u64>(d[v], x + row[v]);
                if ((u64)d[v] < best) best = d[s = v];
            }
    }
    for (auto& x : d) x &= LLONG_MAX;
    return d;
}

signed main() {
    auto d = dense_dijkstra({{}, {0, 0, 4}, {0, LLONG_MAX, 0}}, 1);
}
```

<a id="a86"></a>

### 03.05　堆优化单源距离

[`graph/distances.hpp`](algo/graph/distances.hpp) · 27 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　只求非负图的单源最短距离。
- **复杂度**　时间 O(n+m log(m+2))，含输出空间 O(n+m)。
- **限制**　权非负，有限距离须小于 LLONG_MAX。点从 1 开始。
- **接口**　distances(g,s) 返回距离数组，不可达记 graph_inf。
- **思路**　小根堆存距离和点号，出堆时扔掉过期副本。比较 w 与剩余的距离差，避免先做有符号加法溢出。
- **测试**　[graph_replace](tests/graph_replace.cpp) · [graph_weight](tests/graph_weight.cpp)
- **整题**　[graph_segment_paths](examples/graph_segment_paths.cpp) · [tree_journey](examples/tree_journey.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

inline vector<int> distances(const WeightedGraph& g, int s) {
    vector<int> d(g.size(), graph_inf);
    if (g.size() <= 1) return d;
    d[s] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
    q.emplace(0, s);
    while (!q.empty()) {
        auto [x, u] = q.top();
        q.pop();
        if (x != d[u]) continue;
        for (auto [v, w, id] : g[u])
            if (w < d[v] - x) q.emplace(d[v] = x + w, v);
    }
    return d;
}

signed main() {
    WeightedGraph g(3);
    g[1].push_back({2, 7});
    auto d = distances(g, 1);
}
```

<a id="a87"></a>

### 03.06　单调降键基数堆

[`graph/radix_heap.hpp`](algo/graph/radix_heap.hpp) · 50 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　非负整数键的单调优先队列，支持降键及等键后进先出。
- **复杂度**　n 个点，整轮 m 次入堆共 O(m+241n) 时间、O(n+m) 空间。
- **限制**　点号 1 至 n，n+1 ≤ UINT32_MAX。入堆键不小于上次弹出的键，且小于 LLONG_MAX。未出队点可降键或重入同键，每轮每点只确定一次。
- **接口**　RadixHeap q(d) 引用键数组。push(v,x) 写 d[v]。pop() 返回最小点，返回 0 表示排空并复位。
- **思路**　比较与上次最小键最高不同的十六进制位。取首个非空桶，逆序标掉旧副本，再按原顺序下放，保留等键入队次序。
- **推导**　降键后桶号只会减小或不变。轮到一个桶时，若点仍在堆中，它的最新副本只能在本桶。下放后最高不同位严格降低，每点至多下放 16 次。大桶释放内存，避免同一批点在每层留下容量。
- **测试**　[graph_weight](tests/graph_weight.cpp)

```cpp
// 非负距离单调出队，等距后进先出。点号从 1 起，每轮每点至多确定一次。
struct RadixHeap {
    vector<unsigned> b[241];
    vector<int>& d;
    vector<char> in;
    u64 last = 0;

    explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {
        if (d.size() > UINT32_MAX) throw length_error("RadixHeap");
    }
    void push(int v, int x) {
        in[v] = 1;
        d[v] = x;
        // 最高不同的 4 位组，按组的位置和新数字排序。因 x≥last，新数字必非零。
        int h = bit_width(last ^ x);
        int j = (h - 1) / 4;
        b[h ? 15 * j + ((x >> (4 * j)) & 15) : 0].push_back(v);
    }
    int pop() {
        for (int i = 1;;) {
            while (!b[0].empty()) {
                int v = b[0].back();
                b[0].pop_back();
                if (exchange(in[v], 0)) return v;
            }
            while (i < 241 && b[i].empty()) ++i;
            if (i == 241) return last = 0;
            // 逆扫只留最后一次入桶，再按原顺序下放。每点每层至多下放一次。
            last = LLONG_MAX;
            for (auto& v : b[i] | views::reverse) {
                if (exchange(in[v], 0))
                    last = min<u64>(last, d[v]);
                else
                    v = 0;
            }
            for (int v : b[i])
                if (v) push(v, d[v]);
            b[i].clear();
            if (b[i].capacity() > d.size() / 241) b[i] = vector<unsigned>();
        }
    }
};

signed main() {
    vector<int> d(3);
    RadixHeap q(d);
    q.push(2, 9);
    q.push(2, 6);
    cout << q.pop();
}
```

<a id="a88"></a>

### 03.07　最轻最短路径树

[`graph/dijkstra.hpp`](algo/graph/dijkstra.hpp) · 81 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　非负图的单源最短路。无向图还能得到边权和最小的最短路径树。
- **复杂度**　时间 O(m+241n)，空间 O(n+m)。
- **限制**　点号从 1 开始，n+1 ≤ UINT32_MAX，边权非负，有限距离小于 graph_inf。不可达点的父亲和边号为 0。
- **接口**　dijkstra(g,s) 返回 dist、parent、edge 和确定顺序 order。
- **思路**　等距且末边更轻才重新入堆。父亲按距离非降确定，后入的等距候选末边不会更重，先取它再扩满零边块。
- **推导**　在无向图中，把零权连通块缩成一个点。进入同一块的正权最短路边都从更近的点出发，整块首次出堆前它们已经参与比较。先用最轻的一条进入，再用零权边扩满整块，既避免前驱成环也使树边权和最小。
- **测试**　[graph_directed](tests/graph_directed.cpp) · [graph_paths](tests/graph_paths.cpp) · [graph_weight](tests/graph_weight.cpp)
- **整题**　[graph_shortest_tree](examples/graph_shortest_tree.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

// 非负距离单调出队，等距后进先出。点号从 1 起，每轮每点至多确定一次。
struct RadixHeap {
    vector<unsigned> b[241];
    vector<int>& d;
    vector<char> in;
    u64 last = 0;

    explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {
        if (d.size() > UINT32_MAX) throw length_error("RadixHeap");
    }
    void push(int v, int x) {
        in[v] = 1;
        d[v] = x;
        // 最高不同的 4 位组，按组的位置和新数字排序。因 x≥last，新数字必非零。
        int h = bit_width(last ^ x);
        int j = (h - 1) / 4;
        b[h ? 15 * j + ((x >> (4 * j)) & 15) : 0].push_back(v);
    }
    int pop() {
        for (int i = 1;;) {
            while (!b[0].empty()) {
                int v = b[0].back();
                b[0].pop_back();
                if (exchange(in[v], 0)) return v;
            }
            while (i < 241 && b[i].empty()) ++i;
            if (i == 241) return last = 0;
            // 逆扫只留最后一次入桶，再按原顺序下放。每点每层至多下放一次。
            last = LLONG_MAX;
            for (auto& v : b[i] | views::reverse) {
                if (exchange(in[v], 0))
                    last = min<u64>(last, d[v]);
                else
                    v = 0;
            }
            for (int v : b[i])
                if (v) push(v, d[v]);
            b[i].clear();
            if (b[i].capacity() > d.size() / 241) b[i] = vector<unsigned>();
        }
    }
};

struct ShortestPaths {
    vector<int> dist, parent, edge, order;
};

inline ShortestPaths dijkstra(const WeightedGraph& g, int s) {
    int n = ssize(g);
    ShortestPaths p{vector<int>(n, graph_inf), vector<int>(n), vector<int>(n), {}};
    if (n <= 1) return p;
    RadixHeap q(p.dist);
    q.push(s, 0);
    while (int u = q.pop()) {
        int x = p.dist[u];
        p.order.push_back(u);
        for (auto [v, w, id] : g[u]) {
            u64 t = (u64)x + w, old = p.dist[v];
            // 等距时只在父亲更远即末边更轻时重新入桶。
            if (t < old || (t == old && q.in[v] && x > p.dist[p.parent[v]])) {
                p.parent[v] = u;
                p.edge[v] = id;
                q.push(v, t);
            }
        }
    }
    return p;
}

signed main() {
    WeightedGraph g(3);
    g[1].push_back({2, 7, 1});
    auto p = dijkstra(g, 1);
    cout << p.edge[2];
}
```

<a id="a89"></a>

### 03.08　单边改权与替换路径

[`graph/replacement_paths.hpp`](algo/graph/replacement_paths.hpp) · 133 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　预处理固定两点的最短路，支持独立修改或删除一条边。
- **复杂度**　固定 64 位键，预处理 O(n+m+k log(k+1))，空间 O(n+m)。k 为选中路径的边数，查询 O(1)。
- **限制**　无向图，原权与新权均非负，边号从 1 起。n+1 和 m 均不超过 UINT32_MAX。修改独立，距离达到 LLONG_MAX 视作无穷。
- **接口**　ReplacementPaths(n,edges,s,t) 的 query(id,w) 求改权答案，省略 w 表示删边。不可达返回 graph_inf。
- **思路**　按最短路上的位置划分最短路树。非路径边按绕过的区间长度分桶，各打两个重叠幂段的最小标记。由长到短逆序下放，共用一行。
- **推导**　严格改善时才改父亲，零权环也不破坏树。跨边给两端段号之间的每条树路边提供一个绕行候选。按输入编号排除路径本身，保留平行边。原图超限时仍须检查降权后的答案。
- **测试**　[graph_paths](tests/graph_paths.cpp) · [graph_replace](tests/graph_replace.cpp)
- **整题**　[graph_replacement](examples/graph_replacement.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

// 非负距离单调出队，等距后进先出。点号从 1 起，每轮每点至多确定一次。
struct RadixHeap {
    vector<unsigned> b[241];
    vector<int>& d;
    vector<char> in;
    u64 last = 0;

    explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {
        if (d.size() > UINT32_MAX) throw length_error("RadixHeap");
    }
    void push(int v, int x) {
        in[v] = 1;
        d[v] = x;
        // 最高不同的 4 位组，按组的位置和新数字排序。因 x≥last，新数字必非零。
        int h = bit_width(last ^ x);
        int j = (h - 1) / 4;
        b[h ? 15 * j + ((x >> (4 * j)) & 15) : 0].push_back(v);
    }
    int pop() {
        for (int i = 1;;) {
            while (!b[0].empty()) {
                int v = b[0].back();
                b[0].pop_back();
                if (exchange(in[v], 0)) return v;
            }
            while (i < 241 && b[i].empty()) ++i;
            if (i == 241) return last = 0;
            // 逆扫只留最后一次入桶，再按原顺序下放。每点每层至多下放一次。
            last = LLONG_MAX;
            for (auto& v : b[i] | views::reverse) {
                if (exchange(in[v], 0))
                    last = min<u64>(last, d[v]);
                else
                    v = 0;
            }
            for (int v : b[i])
                if (v) push(v, d[v]);
            b[i].clear();
            if (b[i].capacity() > d.size() / 241) b[i] = vector<unsigned>();
        }
    }
};

// 无向非负图。每次只修改一条边，查询后恢复。
struct ReplacementPaths {
    vector<int> without, through;

    ReplacementPaths(int n, const vector<array<int, 3>>& edges, int s, int t) {
        // 连续存放每个点的出边。仅点号和边号用 32 位。
        struct Arc {
            int w;
            unsigned v, id;
        };
        if (n >= UINT32_MAX || edges.size() > UINT32_MAX)
            throw length_error("ReplacementPaths");
        vector<int> start(n + 2);
        vector<Arc> g(edges.size() * 2);
        for (auto [u, v, w] : edges) ++start[u], ++start[v];
        partial_sum(start.begin(), start.end(), start.begin());
        for (int i = ssize(edges); i; --i) {
            auto [u, v, w] = edges[i - 1];
            g[--start[u]] = {w, (unsigned)v, (unsigned)i};
            g[--start[v]] = {w, (unsigned)u, (unsigned)i};
        }
        vector<int> a(n + 1), edge(n + 1), order;
        auto run = [&](int r) {
            vector<int> x(n + 1, graph_inf);
            RadixHeap q(x);
            q.push(r, 0);
            while (int u = q.pop()) {
                if (r == s) order.push_back(u);
                for (int i = start[u]; i < start[u + 1]; ++i) {
                    auto [w, v, id] = g[i];
                    if (w >= x[v] - x[u]) continue;
                    q.push(v, x[u] + w);
                    if (r == s) a[v] = u, edge[v] = id;
                }
            }
            return x;
        };
        auto f = run(s), d = s == t ? f : run(t);
        int m = edges.size(), k = 0;
        without.assign(m + 1, f[t]);
        through.assign(m + 1, graph_inf);
        // 父亲先出队。用负号标出路径，父数组改存段号，出队序前缀回填路径边。
        for (int v = t; a[v]; v = -a[v]) a[v] = -a[v];
        for (int v : order) {
            if (a[v] < 0)
                order[k++] = edge[v], a[v] = k;
            else
                a[v] = a[a[v]];
        }

        // 跨边按区间长度最高位分桶，非路径边的答案暂作链表。
        int h = bit_width((u64)k);
        vector<int> head(h), tag(k, graph_inf);
        for (int id = 1; id <= m; ++id) {
            auto [u, v, w] = edges[id - 1];
            through[id] = min<u64>({graph_inf, (u64)f[u] + d[v], (u64)f[v] + d[u]});
            int l = min(a[u], a[v]), r = max(a[u], a[v]);
            if (l < r && order[l] != id && through[id] < graph_inf - w)
                without[id] = exchange(head[bit_width((u64)(r - l)) - 1], id);
        }
        // 两个幂长段覆盖一次修改，逆扫只向右半段推标记，左半段仍用原位置。
        for (int j = h - 1; j >= 0; --j) {
            int b = 1LL << j;
            for (int id = head[j]; id; id = exchange(without[id], f[t])) {
                auto [u, v, w] = edges[id - 1];
                int x = through[id] + w;
                for (int i : {min(a[u], a[v]), max(a[u], a[v]) - b})
                    tag[i] = min(tag[i], x);
            }
            if (j)
                for (int i = k - b; i >= 0; --i)
                    tag[i + b / 2] = min(tag[i + b / 2], tag[i]);
        }
        for (int i = 0; i < k; ++i) without[order[i]] = tag[i];
    }
    int query(int id, int w = graph_inf) const {
        return min<u64>(without[id], (u64)through[id] + w);
    }
};

signed main() {
    ReplacementPaths p(2, {{1, 2, 4}, {1, 2, 7}}, 1, 2);
    assert(p.query(1, 9) == 7);
}
```

<a id="a90"></a>

### 03.09　含负边的距离检查

[`graph/checked_distances.hpp`](algo/graph/checked_distances.hpp) · 15 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　把宽整数最短路结果还原为 64 位距离。
- **复杂度**　时间和输出空间 O(n)。
- **限制**　从 1 编号，path_inf 表示未到达，其他值须在 [LLONG_MIN,LLONG_MAX) 内。
- **接口**　checked_distances(d) 返回数组，不可达或下标 0 记 LLONG_MAX，越界抛出 overflow_error。
- **思路**　松弛过程用 i128，得到最终最短路后才检查范围。中途越界的路径可以再经过负边回到范围内。
- **测试**　[graph_signed_extreme](tests/graph_signed_extreme.cpp)

```cpp
constexpr i128 path_inf = i128(1) << 126;
vector<int> checked_distances(const vector<i128>& d) {
    vector<int> a(d.size(), LLONG_MAX);
    for (int i = 1; i < ssize(d); ++i)
        if (d[i] != path_inf) {
            if (d[i] < LLONG_MIN || d[i] >= LLONG_MAX) throw overflow_error("distance");
            a[i] = d[i];
        }
    return a;
}

signed main() {
    auto a = checked_distances({0, -7, path_inf});
    cout << a[1];
}
```

<a id="a91"></a>

### 03.10　Bellman-Ford 扫边法

[`graph/signed_paths.hpp`](algo/graph/signed_paths.hpp) · 59 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从边表求含负边的最短路或检验差分约束是否可行。
- **复杂度**　最坏 O(n+nm) 时间，O(n) 额外空间。
- **限制**　边表无占位，点号 1 至 n，s 为 0 表示所有点起步。有限距离须在 [LLONG_MIN,LLONG_MAX) 内。
- **接口**　bellman_ford(n,edges,s) 返回距离数组，可达负环返回 nullopt，不可达记 LLONG_MAX。
- **思路**　分成至多 64 个连续边块，源点距离改善才激活出边所在块。正扫一轮、反扫两轮、正扫四轮，依次加倍。见证长度超过曾被改善的点数即有负环。
- **推导**　扫块之前先清它的位，块内产生的改善仍能重新激活该块。严格改善的见证路径若重复到达一个点，所夹闭走法必为负。全源最多要试加第 n+1 条边，故先据此检查 64 位范围，必要时用 i128。
- **测试**　[graph_paths](tests/graph_paths.cpp) · [graph_signed_extreme](tests/graph_signed_extreme.cpp)

```cpp
constexpr i128 path_inf = i128(1) << 126;
vector<int> checked_distances(const vector<i128>& d) {
    vector<int> a(d.size(), LLONG_MAX);
    for (int i = 1; i < ssize(d); ++i)
        if (d[i] != path_inf) {
            if (d[i] < LLONG_MIN || d[i] >= LLONG_MAX) throw overflow_error("distance");
            a[i] = d[i];
        }
    return a;
}

optional<vector<int>> bellman_ford(int n, const vector<array<int, 3>>& edges, int s) {
    int m = edges.size(), k = bit_width((u64)((m - 1) / 64));
    // 每块 2^k 条弧，out[u] 用一字记下所有含 u 的出边的块。
    vector<u64> out(n + 1);
    int limit = (LLONG_MAX - 1) / (n + 1);
    bool fit = true;
    for (int i = 0; i < m; i++) {
        auto [u, v, w] = edges[i];
        out[u] |= 1ULL << (i >> k);
        if (w < -limit || w > limit) fit = false;
    }
    auto run = [&](auto inf) -> optional<vector<int>> {
        vector<decltype(inf)> d(n + 1, s ? inf : 0);
        d[s] = 0;
        // 首次降低初值的点数，是无重复改善路径的边数上限。
        int touched = 0;
        vector<int> len(n + 1);
        u64 live = s ? out[s] : ~0ULL;
        // 方向按正 1、反 2、正 4 轮交替加倍。
        for (u64 pass = 1; live; ++pass) {
            int step = bit_width(pass) % 2 ? 1 : -1;
            for (int b = step > 0 ? 0 : 63; (u64)b < 64; b += step)
                if (live >> b & 1) {
                    live ^= 1ULL << b;
                    int l = b << k, r = min(m, (b + 1) << k);
                    for (int i = step > 0 ? l : r - 1; l <= i && i < r; i += step) {
                        auto [u, v, w] = edges[i];
                        if (d[u] != inf && d[u] + w < d[v]) {
                            touched += d[v] == (s ? inf : 0);
                            d[v] = d[u] + w;
                            if ((len[v] = len[u] + 1) > touched) return nullopt;
                            live |= out[v];
                        }
                    }
                }
        }
        if constexpr (sizeof(inf) == 8) {
            d[0] = LLONG_MAX;
            return d;
        } else
            return checked_distances(d);
    };
    return fit ? run(LLONG_MAX) : run(path_inf);
}

signed main() {
    auto d = bellman_ford(2, {{1, 2, -3}}, 0);
}
```

<a id="a92"></a>

### 03.11　SPFA 队列松弛

[`graph/spfa.hpp`](algo/graph/spfa.hpp) · 51 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从邻接表求含负边的最短路，检测源点可达的负环。
- **复杂度**　最坏 O(n+nm) 时间，O(n) 额外空间。
- **限制**　点号 1 至 n，s 为 0 表示所有点起步。有限距离须在 [LLONG_MIN,LLONG_MAX) 内。
- **接口**　spfa(g,s) 返回距离数组，可达负环返回 nullopt，不可达记 graph_inf。
- **思路**　每波只处理波开始时已在队内的点。p[u] 同时记录在队和最近改善者，若前驱重新入队则 u 还会改善。第 k 波的见证至少 k 条边，从第零波算起。
- **推导**　在队顶点再次改善时也要改写前驱。若前驱又进队，当前点可跳过，因为前驱到它的弧仍能严格改善。第 k 波见证至少 k 条边，若 k 超过首次降低初值的顶点数，则已有重复点。
- **测试**　[graph_paths](tests/graph_paths.cpp) · [graph_signed_extreme](tests/graph_signed_extreme.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

constexpr i128 path_inf = i128(1) << 126;
vector<int> checked_distances(const vector<i128>& d) {
    vector<int> a(d.size(), LLONG_MAX);
    for (int i = 1; i < ssize(d); ++i)
        if (d[i] != path_inf) {
            if (d[i] < LLONG_MIN || d[i] >= LLONG_MAX) throw overflow_error("distance");
            a[i] = d[i];
        }
    return a;
}

optional<vector<int>> spfa(const WeightedGraph& g, int s) {
    int n = ssize(g) - 1;
    vector<i128> d(g.size(), s ? path_inf : 0);
    int touched = 0;
    if (s) d[s] = 0;
    vector<int> p(g.size());
    queue<int> q;
    for (int i = s ? s : 1; i <= (s ? s : n); i++) q.push(p[i] = i);
    for (int pass = 0; !q.empty(); ++pass) {
        if (pass > touched) return nullopt;
        for (int k = q.size(); k; --k) {
            int u = q.front();
            q.pop();
            // p 同时表示在队与最近改善者。父亲已重新入队，旧值一定会再降。
            int a = exchange(p[u], 0);
            if (p[a]) continue;
            for (auto [v, w, id] : g[u])
                if (d[u] + w < d[v]) {
                    touched += d[v] == (s ? path_inf : 0);
                    d[v] = d[u] + w;
                    if (v == u || v == a || d[v] < -path_inf) return nullopt;
                    if (!p[v]) q.push(v);
                    p[v] = u;
                }
        }
    }
    return checked_distances(d);
}

signed main() {
    WeightedGraph g(3);
    g[1].push_back({2, -3});
    auto d = spfa(g, 0);
}
```

<a id="a93"></a>

### 03.12　最小加法的一行松弛

[`graph/min_plus_row.hpp`](algo/graph/min_plus_row.hpp) · 20 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　将一行向量平移后与另一行逐项取最小。
- **复杂度**　时间 O(n)，额外空间 O(1)。
- **限制**　两行从 1 开始且等长。LLONG_MAX 表示正无穷。正溢出截为正无穷，负溢出抛出 overflow_error。
- **接口**　min_plus_row(a,b,x) 原位令 a[j]=min(a[j],x+b[j])，允许两行为同一对象。
- **思路**　平移量非负时先将加数截到 LLONG_MAX−x。负平移要跳过无穷并检查负溢出。
- **测试**　[graph_floyd](tests/graph_floyd.cpp)

```cpp
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}

signed main() {
    vector<int> a{0, 4, 9};
    min_plus_row(a, {0, 2, 7}, -1);
    cout << a[1];
}
```

<a id="a94"></a>

### 03.13　有向图 Floyd

[`graph/floyd.hpp`](algo/graph/floyd.hpp) · 29 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　含负边且无负环的全源最短路。
- **复杂度**　时间 O(n³+m)，空间 O(n²)。
- **限制**　边表不占位。有限中间距离须在 [LLONG_MIN,LLONG_MAX) 内，不可达为 LLONG_MAX。
- **接口**　floyd(n,edges) 返回从 1 开始的距离矩阵，重边取较小值。
- **思路**　依次放开中转点 k。对角线始终为零，第 k 行及各行第 k 项不变，可以就地更新。
- **推导**　有向图只取 floyd。带负权时正无穷不能直接与负数相加。非负无向图求环和距离取 min_cycle，它会同时处理两个方向。
- **测试**　[graph_floyd](tests/graph_floyd.cpp) · [graph_paths](tests/graph_paths.cpp)

```cpp
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}

// 有向图，可含负边，无负环。
inline vector<vector<int>> floyd(int n, const vector<array<int, 3>>& edges) {
    vector d(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
    for (int k = 1; k <= n; ++k)
        for (auto& row : d) min_plus_row(row, d[k], row[k]);
    return d;
}

signed main() {
    auto d = floyd(3, {{1, 2, -1}, {2, 3, 4}});
    cout << d[1][3];
}
```

<a id="a95"></a>

### 03.14　无向最小环与全源距离

[`graph/min_cycle.hpp`](algo/graph/min_cycle.hpp) · 41 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求经过至少三个不同顶点的最小环，同时得到无向全源最短路。
- **复杂度**　时间 O(n³+m)，空间 O(n²)。
- **限制**　非负权，平行边取最轻，不计自环和二边环。LLONG_MAX 表示无解、不可达或超限。
- **接口**　min_cycle(n,edges) 返回环长和从 1 开始的距离矩阵，边表不占位。
- **思路**　上三角暂存原边。新点的每个邻居先与已处理邻居闭环，再放宽新行。经新点改善的点对至少有一端被标记，只在该端扫描。
- **推导**　没有经过 k 的旧距离满足三角不等式。新点到 u、v 的首邻分别为 a、b，先扫 a。若经过 k 变短，扫到 b 时必有 x[u]+w(b,k)&lt;d[u][b]，会标记 u。只需从 u 更新两个方向。
- **测试**　[graph_floyd](tests/graph_floyd.cpp) · [graph_paths](tests/graph_paths.cpp)

```cpp
// 非负无向图。返回至少三点的最小环和全源距离，忽略自环与二边环。
inline pair<int, vector<vector<int>>> min_cycle(int n,
                                                const vector<array<int, 3>>& edges) {
    vector d(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (auto [u, v, w] : edges) {
        if (u > v) swap(u, v);
        d[u][v] = min(d[u][v], w);
    }
    int ans = LLONG_MAX;
    vector<int> tag(n + 1);
    for (int k = 1; k <= n; ++k) {
        auto& x = d[k];
        x[k] = 0;
        // 上三角保留原边。先用已经过其他邻居的路径闭环，再加入本边。
        for (int i = 1; i < k; ++i) {
            u64 w = d[i][k];
            ans = min<u64>(ans, w + x[i]);
            if (w >= (u64)x[i]) continue;
            for (int j = 1; j < k; ++j) {
                u64 h = d[i][j];
                if (w + x[j] < h) tag[j] = k;
                x[j] = min<u64>(x[j], w + h);
            }
        }
        // 一条经 k 变短的路，先加入的那一侧必在另一侧加入时被标记。
        for (int i = 1; i < k; ++i) {
            d[i][k] = x[i];
            if (tag[i] != k) continue;
            for (int j = 1; j < k; ++j) {
                u64 t = (u64)x[i] + x[j];
                if (t < (u64)d[i][j]) d[i][j] = d[j][i] = t;
            }
        }
    }
    return {ans, move(d)};
}

signed main() {
    auto [c, d] = min_cycle(3, {{1, 2, 4}, {2, 3, 2}, {3, 1, 1}});
    cout << c;
}
```

<a id="a96"></a>

### 03.15　最小加法矩阵乘法

[`graph/min_plus.hpp`](algo/graph/min_plus.hpp) · 31 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　合并两段路径费用，可同时与已有费用逐项取小。
- **复杂度**　a 为 p×q，b 为 q×r。正维时间 O(pqr)，结果占 O(pr)。
- **限制**　矩阵从 1 开始，LLONG_MAX 表示无穷。正溢出截断，负溢出抛出异常。
- **接口**　min_plus(a,b,c) 返回 min(c,a⊗b)。省略 c 表示全无穷，输入不变。
- **思路**　按中间点 k 放宽左侧各行。右侧整行不可达时跳过，逐项计算交给行松弛。
- **测试**　[graph_floyd](tests/graph_floyd.cpp) · [graph_paths](tests/graph_paths.cpp)

```cpp
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}

inline vector<vector<int>> min_plus(const vector<vector<int>>& a,
                                    const vector<vector<int>>& b,
                                    vector<vector<int>> c = {}) {
    if (a.empty() || b.empty()) return {};
    if (c.empty()) c.assign(a.size(), vector<int>(b.back().size(), LLONG_MAX));

    for (int k = 1; k < ssize(b); ++k)
        if (!b[k].empty() && ranges::min(b[k]) != LLONG_MAX)
            for (int i = 1; i < ssize(a); ++i) min_plus_row(c[i], b[k], a[i][k]);
    return c;
}

signed main() {
    vector<vector<int>> a{{0}, {0, 2}};
    cout << min_plus(a, a)[1][1];
}
```

<a id="a97"></a>

### 03.16　边权取反次数倍增

[`graph/floyd_power.hpp`](algo/graph/floyd_power.hpp) · 61 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　有向图中至多 k 次取反当前经过的边权，求所有点对最低费用。
- **复杂度**　时间 O(m+n³ log(k+2))，空间 O(n²)。
- **限制**　k 非负，可重复经过同一条边。原图无负环，有限中间距离在 [LLONG_MIN,LLONG_MAX) 内。
- **接口**　discount_paths(n,edges,k) 返回费用矩阵，不可达为 LLONG_MAX。非正边无须取反。
- **思路**　从最高位读 k。偶数上限将两段自乘，奇数上限可把一条取反边夹在中间。只在上限为 1 时剔除可被更低费用路径替代的取反边。
- **推导**　最优游走一旦用到取反边 u 到 v，至多一次取反的最优费用就必须等于它的负权，否则替换后会更便宜。后续不能重新筛边。单点权 1 自环，上限 7 若在上限 3 时再筛会少用一次。
- **测试**　[graph_floyd](tests/graph_floyd.cpp) · [graph_paths](tests/graph_paths.cpp)
- **整题**　[graph_negate](examples/graph_negate.cpp)

```cpp
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}

// 有向图，可含负边，无负环。
inline vector<vector<int>> floyd(int n, const vector<array<int, 3>>& edges) {
    vector d(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
    for (int k = 1; k <= n; ++k)
        for (auto& row : d) min_plus_row(row, d[k], row[k]);
    return d;
}

inline vector<vector<int>> min_plus(const vector<vector<int>>& a,
                                    const vector<vector<int>>& b,
                                    vector<vector<int>> c = {}) {
    if (a.empty() || b.empty()) return {};
    if (c.empty()) c.assign(a.size(), vector<int>(b.back().size(), LLONG_MAX));

    for (int k = 1; k < ssize(b); ++k)
        if (!b[k].empty() && ranges::min(b[k]) != LLONG_MAX)
            for (int i = 1; i < ssize(a); ++i) min_plus_row(c[i], b[k], a[i][k]);
    return c;
}

inline vector<vector<int>> discount_paths(int n, const vector<array<int, 3>>& edges,
                                          int k) {
    auto d = floyd(n, edges);
    if (!k) return d;
    vector b(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (auto [u, v, w] : edges)
        if (w > 0) b[u][v] = min(b[u][v], -w);
    for (int h = bit_width((u64)k) - 1; h >= 0; --h) {
        // 奇数次把一条取反边放在正中。没有取反的路径仍可沿用 d。
        auto e = k >> h & 1 ? min_plus(d, min_plus(b, d), d) : min_plus(d, d);
        if (e == d) break;
        d = move(e);
        // 只在第一次筛边。比至多一次的最优解贵，永远不必取反这条边。
        if (k >> h == 1)
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    if (d[i][j] != b[i][j]) b[i][j] = LLONG_MAX;
    }
    return d;
}

signed main() {
    auto d = discount_paths(2, {{1, 2, 5}}, 1);
}
```

<a id="a98"></a>

### 03.17　至多 k 条免费边

[`graph/layered_paths.hpp`](algo/graph/layered_paths.hpp) · 77 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　至多免费经过 k 条边，求源点到各点的最小费用。
- **复杂度**　K=min(k,n−1)，时间 O((m+241n) min(K+1,n−K))，空间 O(n+m)。
- **限制**　点从 1 开始，n+1 ≤ UINT32_MAX。边权及 k 非负，最终有限距离小于 LLONG_MAX。
- **接口**　free_edge_paths(g,s,k) 返回各点距离，不可达为 graph_inf。
- **思路**　只扩展本层改进的点。按出队逆序原位松弛免费边，防止用到本轮新值。付费边达到 n−1−K 条后，简单路剩余部分能全免。
- **推导**　新免费边只有在源点旧距离严格小于目标旧距离时才有效，逆序扫描保证目标若也在旧序列中，已先用完旧值。到某点最少要走 h 条边，它只能在第 h−(n−1−K) 到第 h 层改进。
- **测试**　[graph_paths](tests/graph_paths.cpp) · [graph_weight](tests/graph_weight.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

// 非负距离单调出队，等距后进先出。点号从 1 起，每轮每点至多确定一次。
struct RadixHeap {
    vector<unsigned> b[241];
    vector<int>& d;
    vector<char> in;
    u64 last = 0;

    explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {
        if (d.size() > UINT32_MAX) throw length_error("RadixHeap");
    }
    void push(int v, int x) {
        in[v] = 1;
        d[v] = x;
        // 最高不同的 4 位组，按组的位置和新数字排序。因 x≥last，新数字必非零。
        int h = bit_width(last ^ x);
        int j = (h - 1) / 4;
        b[h ? 15 * j + ((x >> (4 * j)) & 15) : 0].push_back(v);
    }
    int pop() {
        for (int i = 1;;) {
            while (!b[0].empty()) {
                int v = b[0].back();
                b[0].pop_back();
                if (exchange(in[v], 0)) return v;
            }
            while (i < 241 && b[i].empty()) ++i;
            if (i == 241) return last = 0;
            // 逆扫只留最后一次入桶，再按原顺序下放。每点每层至多下放一次。
            last = LLONG_MAX;
            for (auto& v : b[i] | views::reverse) {
                if (exchange(in[v], 0))
                    last = min<u64>(last, d[v]);
                else
                    v = 0;
            }
            for (int v : b[i])
                if (v) push(v, d[v]);
            b[i].clear();
            if (b[i].capacity() > d.size() / 241) b[i] = vector<unsigned>();
        }
    }
};

vector<int> free_edge_paths(const WeightedGraph& g, int s, int k) {
    vector<int> d(g.size(), graph_inf);
    if (g.size() <= 1) return d;
    int limit = max(0LL, ssize(g) - 2 - k);
    vector<int> paid(g.size()), order;
    RadixHeap q(d);
    q.push(s, 0);
    for (;;) {
        while (int u = q.pop()) {
            order.push_back(u);
            if (paid[u] < limit)
                for (auto [v, w, id] : g[u])
                    if (w < d[v] - d[u]) q.push(v, d[u] + w), paid[v] = paid[u] + 1;
        }
        if (!k-- || order.empty()) return d;
        // 按旧距离降序取免费边，较晚才改写的点已用过其旧值。
        for (int u : views::reverse(order))
            for (auto [v, w, id] : g[u])
                if (d[u] < d[v]) q.push(v, d[u]), paid[v] = paid[u];
        order.clear();
    }
}

signed main() {
    WeightedGraph g(3);
    g[1].push_back({2, 9});
    auto d = free_edge_paths(g, 1, 1);
}
```

<a id="a99"></a>

### 03.18　同余最短路与余数环

[`graph/residue_paths.hpp`](algo/graph/residue_paths.hpp) · 53 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计闭区间内有多少整数能写成给定非负整数的非负整数组合。
- **复杂度**　q 为最小正数，g 为公约数，m=q/g。建表 O(n(m+1))，空间 O(m)，查询 O(m)。全零时建表 O(n)，查询 O(1)。
- **限制**　面值非负，无占位，m 须能开数组。允许 0，空和为 0。
- **接口**　ResiduePaths p(a)，count(l,r) 返回 i128。有正数时 minimum(i) 返回原余数 i 的最小值，0 ≤ i &lt; q，不可达记 2 的 126 次方。
- **思路**　只存可达余数的最小商。加一个面值形成若干余数环。只走有可达点的环，绕一周后继续松弛到第一个不改善的位置。
- **推导**　每个可达余数的最小值都对应一条简单路，商小于 LLONG_MAX。若新增余数为 r，环按模 gcd(m,r) 分类。把已处理余数与 m 的公约数更新为 d 后，只需处理编号是 d 倍数的环。
- **测试**　[graph_paths](tests/graph_paths.cpp) · [graph_signed_extreme](tests/graph_signed_extreme.cpp)
- **整题**　[graph_residues](examples/graph_residues.cpp)

```cpp
struct ResiduePaths {
    int q = 0, g = 0;
    vector<u64> level;
    explicit ResiduePaths(const vector<int>& a) {
        for (int x : a)
            if (x) {
                if (!q || x < q) q = x;
                g = gcd(g, x);
            }
        if (!q) return;
        int m = q / g, d = m;
        level.assign(m, LLONG_MAX);
        level[0] = 0;
        for (int x : a) {
            int r = x % q / g;
            u64 w = x / q;
            if (level[r] <= w) continue;
            int k = gcd(m, r);
            // 只处理与上一轮可达余数相交的环。
            d = gcd(d, r);
            for (int i = 0; i < k; i += d) {
                int u = i, left = m / k;
                for (;;) {
                    u64 t = level[u] + w;
                    if ((u += r) >= m) u -= m, ++t;
                    // 闭环后继续到首次不改善。
                    if (--left <= 0 && level[u] <= t) break;
                    level[u] = min(level[u], t);
                }
            }
        }
    }
    i128 minimum(int i) const {
        return i % g ? i128(1) << 126 : i128(level[i / g]) * q + i;
    }
    i128 count(int l, int r) const {
        l = max(0LL, l);
        if (l > r) return 0;
        if (!q) return l == 0;
        u64 a = l / q, b = r / q, ans = 0;
        int p = (u64(l % q) + g - 1) / g, s = r % q / g;
        for (int i = 0; i < ssize(level); ++i) {
            u64 lo = max(level[i], a + (i < p)), hi = b + (i <= s);
            if (lo < hi) ans += hi - lo;
        }
        return ans;
    }
};

signed main() {
    ResiduePaths p({4, 6});
    i128 count = p.count(1, 20);
}
```

<a id="a100"></a>

### 03.19　迭代 Tarjan 分量编号

[`graph/scc_ids.hpp`](algo/graph/scc_ids.hpp) · 41 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　流式读取出边，只求强连通分量数和逆拓扑编号。
- **复杂度**　时间 O(n+m)，另用两个长度 n+1 的 T 数组，出边游标另计。
- **限制**　点从 1 开始。next(u) 每次返回一个邻点，耗尽返回 0。有符号 T 默认用 int，须能表示 −n 至 n。
- **接口**　scc_ids&lt;T&gt;(n,next) 返回分量数与 id。跨分量边从大编号指向小编号。
- **思路**　负值记访问中的 low，正值记分量号。low 一旦严格下降就将父亲记为负数，回溯时非根复用父指针入栈，分量根一次弹掉本分量。
- **推导**　负号只能设置一次。若 3 先连 2 再连 1，low 可连续下降两次，反复翻转符号会误判根。回溯栈上 low 不早于根的点按后序连续成段，两点环说明相等时也要弹出。
- **测试**　[graph_condensation](tests/graph_condensation.cpp)

```cpp
// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

signed main() {
    vector<int> to{0, 2, 1};
    auto [cnt, id] = scc_ids(2, [&](int u) { return exchange(to[u], 0); });
    cout << cnt;
}
```

<a id="a101"></a>

### 03.20　强连通分量与缩点

[`graph/scc.hpp`](algo/graph/scc.hpp) · 60 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　将有向图按强连通分量压缩为 DAG。
- **复杂度**　时间 O(n+m)，求分量额外空间 O(n)，另建缩点图至多 O(n+m)。
- **限制**　邻接表从 1 开始。缩点保留重边，忽略分量内边。
- **接口**　Scc s(g) 提供 count、id、condensation(g)。紧凑图可用 Scc(n,next)，next(u) 每次返回一个邻点，耗尽后返回 0。
- **思路**　每点一个出边游标，调用迭代 Tarjan。再扫邻接表，将端点分量不同的边加入缩点图。
- **推导**　仍未染色的已回溯点可经树边和已扫过的边回到路径上的祖先。一个点结束时 low 未下降，恰好是分量根。弹出栈顶所有 low 不早于它的点，得到逆拓扑序，跨分量边从大编号指向小编号。
- **测试**　[graph_condensation](tests/graph_condensation.cpp) · [graph_directed](tests/graph_directed.cpp)

```cpp
// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

struct Scc {
    int count;
    vector<int> id;

    explicit Scc(const vector<vector<int>>& g)
        : Scc(ssize(g) - 1, [&g, pos = vector<int>(g.size())](int u) mutable {
              return pos[u] < ssize(g[u]) ? g[u][pos[u]++] : 0LL;
          }) {}
    Scc(int n, auto next) { tie(count, id) = scc_ids(n, move(next)); }

    vector<vector<int>> condensation(const vector<vector<int>>& g) const {
        vector<vector<int>> dag(count + 1);
        for (int u = 1; u < ssize(g); ++u)
            for (int v : g[u])
                if (id[u] != id[v]) dag[id[u]].push_back(id[v]);
        return dag;
    }
};

signed main() {
    vector<vector<int>> g{{}, {2}, {1, 3}, {}};
    Scc s(g);
    auto dag = s.condensation(g);
}
```

<a id="a102"></a>

### 03.21　非负差分约束

[`graph/difference_constraints.hpp`](algo/graph/difference_constraints.hpp) · 46 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求非负增量下界约束的逐点最小解。
- **复杂度**　时间和空间 O(n+m)。
- **限制**　约束 (u,v,w) 表示 x[v] ≥ x[u]+w，w 非负，变量用有符号 64 位整数。
- **接口**　least_assignment(n,edges,base) 统一下界 base 默认 0，返回下标从 1 开始的最小解，无解或超过 LLONG_MAX 返回 nullopt。
- **思路**　沿反向边迭代 Tarjan。未出栈前驱的边在分量内，正权即矛盾。已定值的前驱直接传递下界，分量出栈时统一赋值。
- **推导**　沿有向环把所有不等式相加，要求环权和不大于 0。边权非负时，分量内任一正权边都导致矛盾。可行时同分量的变量必相等。
- **测试**　[graph_condensation](tests/graph_condensation.cpp) · [graph_directed](tests/graph_directed.cpp)
- **整题**　[graph_candies](examples/graph_candies.cpp)

```cpp
// x[v] >= x[u] + w，w 非负。反向 DFS，分量内部只许零边。
inline optional<vector<int>> least_assignment(int n, const vector<array<int, 3>>& edges,
                                              int base = 0) {
    int m = ssize(edges), t = -2 * n - 2, top = 0;
    vector<int> h(n + 1, -1), nxt(m), low(n + 1), p(n + 1), x(n + 1, base);
    for (int i = 0; i < m; ++i) nxt[i] = exchange(h[edges[i][1]], i);
    for (int s = 1; s <= n; ++s) {
        if (low[s]) continue;
        int u = s;
        while (u) {
            if (!low[u]) low[u] = t += 2;
            int& i = h[u];
            if (i < 0) {
                int v = u;
                u = p[v];
                if (low[v] & 1)
                    p[v] = exchange(top, v);
                else {
                    while (top && low[top] >= low[v]) {
                        x[top] = x[v];
                        low[top] = 1;
                        top = p[top];
                    }
                    low[v] = 1;
                }
                continue;
            }
            auto [v, b, w] = edges[i];
            if (!low[v]) {
                p[v] = u;
                u = v;
                continue;
            }
            i = nxt[i];
            if (w && (low[v] < 0 || x[v] > LLONG_MAX - w)) return nullopt;
            low[u] = min(low[u], low[v] | 1);
            x[u] = max(x[u], x[v] + w);
        }
    }
    x[0] = 0;
    return x;
}

signed main() {
    auto a = least_assignment(2, {{1, 2, 1}}, 1);
}
```

<a id="a103"></a>

### 03.22　区间下界与最少置一

[`graph/minimum_ones.hpp`](algo/graph/minimum_ones.hpp) · 28 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在区间计数下界限制下，构造 1 最少的二进制序列。
- **复杂度**　时间和空间 O(n+m)。
- **限制**　仅限下界，每条限制 (l,r,k) 表示合法闭区间内至少 k 个 1。
- **接口**　minimum_ones(n,limits) 返回 1 起的序列，无解为空。
- **思路**　按右端点分桶，已扫过的桶头改存零位置栈。区间容许 cap 个零，若倒数第 cap+1 个零仍在区间内就弹栈。最后从右到左还原。
- **推导**　已选位置足以满足先前的约束。任一最优补全若在当前区间选了更靠左的空位，可把它换到最右空位。之后的右端点都不小于当前右端点，原来覆盖左边位置的后续区间仍覆盖新位置。
- **测试**　[graph_condensation](tests/graph_condensation.cpp) · [graph_directed](tests/graph_directed.cpp)
- **整题**　[graph_minimum_ones](examples/graph_minimum_ones.cpp)

```cpp
// [l,r] 至少有 k 个 1，缺几个就选区间内最右的几个 0。
inline optional<vector<int>> minimum_ones(int n, const vector<array<int, 3>>& limits) {
    vector<int> a(n + 1), next(limits.size() + 1);
    for (int i = 1; i <= ssize(limits); ++i) {
        auto [l, r, k] = limits[i - 1];
        if (k > r - l + 1) return nullopt;
        if (k > 0) next[i] = exchange(a[r], i);
    }
    int t = 0;
    for (int r = 1; r <= n; ++r) {
        int i = a[r];
        a[++t] = r; // a[1..t] 存零位置，t <= r，不会覆盖后续桶头。
        for (; i; i = next[i]) {
            auto [l, b, k] = limits[i - 1];
            int cap = r - l + 1 - k;
            while (t > cap && a[t - cap] >= l) --t;
        }
    }
    for (int r = n; r; --r) {
        a[r] = a[t] != r;
        t -= !a[r];
    }
    return a;
}

signed main() {
    auto a = minimum_ones(4, {{2, 4, 2}});
}
```

<a id="a104"></a>

### 03.23　桥、割点与双连通分量

[`graph/lowlink.hpp`](algo/graph/lowlink.hpp) · 95 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在无向多重图中找桥、割点、边双和点双，给边双内的边作强连通定向。
- **复杂度**　时间和空间 O(n+m)。
- **限制**　输入无占位边表，边号从 1 开始。自环保留定向但不计入点双，孤立点独立成树。
- **接口**　Lowlink(n,edges) 提供 bridge、cut、边双编号 component、数量 count、orientation 及点双边表 blocks。block_tree(true) 在圆方森林末尾加虚根。
- **思路**　迭代 DFS，定向表先借作邻接后继。树边向下、返祖边向上。回溯时由入树边在栈中的位置切出点双，另弹出边双。
- **推导**　对 DFS 树边 u 到 v，若 low[v] &gt; dfn[u] 则是桥。等号允许绕回 u，仍可能在删去 u 后断开。判断割点时非根取大于等于，根则看 DFS 子树个数。重边要按边号排除父边。
- **测试**　[graph_undirected](tests/graph_undirected.cpp) · [graph_undirected_extra](tests/graph_undirected_extra.cpp)

```cpp
// 无向多重图。边号从 1 开始，自环保留定向，不计入点双。
struct Lowlink {
    int n, count = 0;
    vector<int> component, roots;
    vector<char> bridge, cut;
    vector<array<int, 2>> orientation;
    vector<vector<int>> blocks{{}};

    Lowlink(int n, const vector<array<int, 2>>& edges)
        : n(n), component(n + 1), bridge(edges.size() + 1), cut(n + 1),
          orientation(edges.size() + 1) {
        vector<int> head(n + 1), dfn(n + 1), low(n + 1), st, pending{0};
        // 两个端点的后继暂存于定向表。自环直接定向。
        for (int i = ssize(edges); i; --i) {
            auto [u, v] = edges[i - 1];
            if (u == v)
                orientation[i] = {u, v};
            else
                orientation[i] = {exchange(head[u], i), exchange(head[v], i)};
        }
        auto enter = [&](int u) {
            st.push_back(u);
            dfn[u] = low[u] = st.size();
            component[u] = ssize(pending) - 1;
            return u;
        };
        for (int s = 1; s <= n; ++s) {
            if (dfn[s]) continue;
            roots.push_back(s);
            int u = enter(s), children = 0;
            while (u) {
                int id = head[u];
                if (id) {
                    auto [a, b] = edges[id - 1];
                    int k = u == b, v = a ^ b ^ u;
                    auto& e = orientation[id];
                    head[u] = exchange(e[k], -1);
                    if (e[!k] < 0) {
                        e = {v, u};
                        continue;
                    }
                    pending.push_back(id);
                    if (dfn[v])
                        low[u] = min(low[u], dfn[v]);
                    else
                        u = enter(v);
                    continue;
                }
                // 入树弧在边栈里的下标，恰好是待分离点双的起点。
                int l = component[u], e = pending[l], p = orientation[e][0];
                if (low[u] == dfn[u]) {
                    ++count;
                    while (ssize(st) >= dfn[u]) {
                        component[st.back()] = count;
                        st.pop_back();
                    }
                }
                if (!p) break;
                low[p] = min(low[p], low[u]);
                if (low[u] >= dfn[p]) {
                    cut[p] = p != s || ++children > 1;
                    bridge[e] = low[u] > dfn[p];
                    blocks.emplace_back(pending.begin() + l, pending.end());
                    pending.resize(l);
                }
                u = p;
            }
        }
    }

    // 圆点 1..n，方点 n+i 对应 blocks[i]。末尾可加虚根。
    vector<vector<int>> block_tree(bool join = false) const {
        vector<vector<int>> g(n + blocks.size() + join);
        auto link = [&](int u, int v) {
            g[u].push_back(v);
            g[v].push_back(u);
        };
        for (int i = 1; i < ssize(blocks); ++i) {
            int b = n + i;
            link(orientation[blocks[i].front()][0], b);
            for (int id : blocks[i]) {
                int u = orientation[id][1];
                if (g[u].empty() || g[u].back() != b) link(u, b);
            }
        }
        if (join)
            for (int u : roots) link(u, ssize(g) - 1);
        return g;
    }
};

signed main() {
    Lowlink g(3, {{1, 2}, {1, 2}, {2, 3}});
    auto forest = g.block_tree();
}
```

<a id="a105"></a>

### 03.24　圆方树动态路径查询

[`graph/block_cut_paths.hpp`](algo/graph/block_cut_paths.hpp) · 97 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　查询两点间必经点数量及所有简单路径上的最小点权，支持单点赋值。
- **复杂度**　建树时间、空间 O(n+m)，修改和必经点计数 O(log(n+1))，最小值 O(log²(n+1))。
- **限制**　无向图，点权数组从 1 开始。必经点包含端点，不连通时计数为 0 且最小值为空。
- **接口**　BlockCutPaths(a,edges) 传入点权与无占位边表。mandatory(u,v) 计数，minimum(u,v) 查询，set(u,w) 修改。
- **思路**　返祖时弹出失效分界，回溯时确定点双。只给方点剖链。每个圆点按父方点分组，只占一个叶子。查询整组后再补最高圆点。
- **推导**　分界栈存父圆点的入栈位置。返祖只能弹掉位置更大的分界，等号要留下。重儿子不必最大，只要保证轻儿子不超过父子树的一半。
- **测试**　[graph_undirected](tests/graph_undirected.cpp) · [graph_undirected_extra](tests/graph_undirected_extra.cpp)
- **整题**　[graph_block_paths](examples/graph_block_paths.cpp)

```cpp
struct BlockCutPaths {
    int n;
    vector<int> id, pos, tree, end;
    vector<array<int, 2>> chain;
    BlockCutPaths(const vector<int>& a, const vector<array<int, 2>>& edges)
        : n(max<int>(0, ssize(a) - 1)), id(n + 1), pos(n + 1), tree(2 * n + 1) {
        vector<int> head(n + 1);
        for (auto e : edges)
            for (int u : e) ++head[u];
        for (int i = 1; i <= n; ++i) head[i] += head[i - 1] + 1;
        vector<int> adj(head[n] + 1);
        for (auto [u, v] : edges) adj[--head[u]] = v, adj[--head[v]] = u;
        // tree 前段顺存方点的父圆点，逆存候选分界。后段存未归组的圆点。
        int m = 0, l = 0, t = n;
        for (int s = 1; s <= n; ++s)
            for (int u = pos[s] ? 0 : s; u;) {
                if (!pos[u]) tree[n + (pos[u] = ++l)] = u;
                if (int v = adj[head[u]++]) {
                    if (pos[v])
                        while (tree[t] > pos[v]) ++t;
                    else
                        tree[--t] = pos[u], id[v] = u, u = v;
                    continue;
                }
                int v = id[u];
                if (v && tree[t] == pos[v]) {
                    tree[++m] = v;
                    ++t;
                    while (l >= pos[u]) id[tree[n + l--]] = m;
                }
                u = v;
            }

        vector<int>().swap(adj);
        head.assign(m + 1, 0);
        end.resize(m + 2);
        // 方点按子先父后编号。超过先前儿子总大小时，改选这条重边。
        for (int i = 1; i <= m; ++i) {
            int p = id[tree[i]];
            if (++end[i] > end[p] && p) head[p] = i;
            end[p] += end[i];
        }
        // 整条链连续编号，head 从重儿子改作新编号。
        chain.resize(m + 1);
        for (int i = m, k = 0; i; --i)
            for (int t = k + 1, j = i; j && end[j]; j = exchange(head[j], k)) {
                chain[++k] = {t, tree[j]};
                end[j] = 0;
            }
        end[0] = n;
        for (int i = 1; i <= n; ++i) ++end[id[i] = head[id[i]]];
        partial_sum(end.begin(), end.end(), end.begin());
        for (int i = 1; i <= n; ++i) tree[pos[i] = --end[id[i]]] = a[i];
        for (int i = n - 1; i > 0; --i) tree[i] = min(tree[2 * i], tree[2 * i + 1]);
    }
    // 逐段给出路径上的方点，返回最高圆点。跨分量返回 0。
    int path(int u, int v, auto visit) const {
        for (;;) {
            if (id[u] > id[v]) swap(u, v);
            int x = id[u], y = id[v], t = chain[y][0];
            if (x >= t) {
                if (x < y) v = chain[x + 1][1];
                visit(x + (u == v), y + 1);
                return u == v ? u : chain[x][1];
            }
            visit(t, y + 1);
            v = chain[t][1];
        }
    }
    int mandatory(int u, int v) const {
        int d = 1;
        return path(u, v, [&](int l, int r) { d += r - l; }) ? d : 0;
    }
    void set(int u, int w) {
        for (int i = pos[u]; i && tree[i] != w; i /= 2) {
            tree[i] = w;
            w = min(w, tree[i ^ 1]);
        }
    }
    optional<int> minimum(int u, int v) const {
        int ans = LLONG_MAX;
        int a = path(u, v, [&](int l, int r) {
            for (l = end[l], r = end[r]; l < r; l /= 2, r /= 2) {
                if (l & 1) ans = min(ans, tree[l++]);
                if (r & 1) ans = min(ans, tree[--r]);
            }
        });
        if (!a) return nullopt;
        return min(ans, tree[pos[a]]);
    }
};

signed main() {
    BlockCutPaths p({0, 3, 4}, {{1, 2}});
    p.set(2, -1);
    auto w = p.minimum(1, 2);
}
```

<a id="a106"></a>

### 03.25　仙人掌最短距离

[`graph/cactus.hpp`](algo/graph/cactus.hpp) · 141 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　预处理带权仙人掌，查询任意两点的最短距离。
- **复杂度**　预处理时间和空间 O(n+m)，查询 O(1)。
- **限制**　无向非负权图，n &lt; INT32_MAX。允许不连通、平行双边环和自环。同一边属于多个简单环时抛 invalid_argument。
- **接口**　Cactus(n,edges) 的 distance(u,v) 返回 i128，断开返回 -1。
- **思路**　返祖时标出入环的父边及短弧。沿桥传递入口，同环不同入口直接算，其他情况在一棵 DFS 树上至多查两次 LCA。
- **推导**　x 为两点 LCA。若它在环的中途，至多一端在续环儿子 c 的子树里。按先序取第一项不早于 c 的端点与环尾求 LCA，若没有就任选一端。相同入口不能当作两支独立路径。
- **测试**　[graph_undirected](tests/graph_undirected.cpp) · [graph_undirected_extra](tests/graph_undirected_extra.cpp)
- **整题**　[graph_cactus](examples/graph_cactus.cpp)

```cpp
struct LcaRmq {
    vector<unsigned> in, label, mask, up;
    static unsigned low(unsigned x) { return x & -x; }

    explicit LcaRmq(const vector<vector<int>>& g = {}, int root = 1) {
        int n = ssize(g) - 1;
        if (n <= 0) return;
        assert(1 <= root && root <= n);
        if (n > INT32_MAX) throw length_error("LcaRmq");
        in.resize(n + 1);
        mask.resize(n + 1);
        up.resize(n + 1);
        // 左边存 DFS 序，右边作栈，mask 暂存父亲。
        up[n] = root;
        for (int i = 1, k = n; i <= n; ++i) {
            int u = up[k++];
            up[i] = u;
            in[u] = i;
            for (int v : g[u])
                if (v != mask[u]) {
                    mask[v] = u;
                    up[--k] = v;
                }
        }
        build();
    }
    explicit LcaRmq(const auto& h)
        : in(h.in.begin(), h.in.end()), mask(h.parent.begin(), h.parent.end()),
          up(h.rev.begin(), h.rev.end()) {
        if (h.n > INT32_MAX) throw length_error("LcaRmq");
        build();
    }
    void build() {
        label = in;
        for (int u : views::reverse(up)) {
            int p = mask[u];
            if (p && low(label[p]) < low(label[u])) label[p] = label[u];
        }
        // 逆序号表改存所在同标链的链顶之父。
        for (auto& x : up) {
            int u = x, p = mask[u];
            mask[u] = mask[p] | low(label[u]);
            x = label[u] == label[p] ? up[in[p]] : p;
        }
    }
    int lca(int u, int v) const {
        unsigned d = bit_floor((label[u] ^ label[v]) | 1u);
        unsigned h = low(mask[u] & mask[v] & -d);
        auto lift = [&](unsigned x) {
            unsigned k = bit_floor(mask[x] & (h - 1));
            return k ? up[(label[x] & -k) | k] : x;
        };
        u = lift(u);
        v = lift(v);
        return in[u] < in[v] ? u : v;
    }
};

struct Cactus {
    LcaRmq f;
    // d 为根距，t 区分两个半环。z 是环尾，c 正指下一点，负指沿桥回到的入口。
    struct Point {
        i128 d : 96, z : 32, t : 96, c : 32;
    };
    vector<Point> h;
    Cactus(int n, const vector<array<int, 3>>& edges) {
        if (n >= INT32_MAX) throw length_error("Cactus");
        h.resize(n + 2);
        vector<int> head(n + 1), next(2 * edges.size() + 2);
        for (int i = 2; i < ssize(next); i++)
            next[i] = exchange(head[edges[i / 2 - 1][i & 1]], i);
        auto& p = f.mask;
        p.resize(n + 2);
        f.in.resize(n + 2);
        f.up = {0, (unsigned)n + 1};
        f.up.reserve(n + 2);
        for (int s = 1; s <= n; ++s) {
            if (p[s]) continue;
            p[s] = n + 1;
            f.up.push_back(s);
            for (int u = s; u != n + 1;) {
                int i = head[u];
                if (!i) {
                    u = p[u];
                    continue;
                }
                head[u] = exchange(next[i], -1);
                if (next[i ^ 1] < 0) continue;
                auto [a, b, w] = edges[i / 2 - 1];
                int v = a ^ b ^ u;
                if (!p[v]) {
                    p[v] = u;
                    h[v].t = h[u].t + w;
                    h[v].d = w;
                    f.up.push_back(u = v);
                    continue;
                }
                // 向上标记每条入环的父边，环顶仍留给上一层。
                i128 len = h[u].t - h[v].t + w;
                for (int x = u, y = v; x != v; y = x, x = p[x]) {
                    if (h[x].z) throw invalid_argument("not a cactus");
                    i128 d = h[x].t - h[v].t, t = min(d, len - d);
                    h[x] = {t, u, d > t ? len : 0, y};
                }
            }
        }
        // 先序累加。环尾的下一点是环顶，根距 D，两侧标记 2D 和 2D+环长。
        for (int i = 1; i <= n + 1; ++i) {
            int x = f.up[i], z = h[x].z, v = z ? h[z].c : p[x];
            f.in[x] = i;
            h[x].d += h[v].d;
            if (z)
                h[x].t += 2 * h[v].d;
            else
                h[x].z = h[v].z, h[x].c = -at(v);
        }
        f.build();
    }
    int at(int u) const { return h[u].c > 0 ? u : -h[u].c; }
    i128 distance(int u, int v) const {
        i128 s = h[u].d + h[v].d;
        int x = at(u), y = at(v);
        if (h[u].z != h[v].z || x == y) {
            x = f.lca(u, v);
            if (x == ssize(h) - 1) return -1;
            int z = h[x].z, c = h[x].c;
            if (c <= 0 || x == z) return s - 2 * h[x].d;
            if (f.in[u] > f.in[v]) swap(u, v);
            // 至多一端在续环儿子 c 的子树中，取先序首个不早于 c 的端点。
            int p = f.in[u] >= f.in[c] ? u : v;
            y = f.lca(p, z);
        }
        i128 d = h[x].d, e = h[y].d, a = h[x].t, b = h[y].t;
        return s - (a == b ? 2 * min(d, e) : max(min(a, b), 2 * (d + e) - max(a, b)));
    }
};

signed main() {
    Cactus c(3, {{1, 2, 2}, {2, 3, 3}, {1, 3, 6}});
    i128 d = c.distance(1, 3);
}
```

<a id="a107"></a>

### 03.26　2-SAT 与组内互斥

[`graph/two_sat.hpp`](algo/graph/two_sat.hpp) · 103 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　判断二元布尔约束是否有解并构造赋值，支持一组文字中至多一个为真。
- **复杂度**　长度 k 的互斥组摊还 O(k) 时间，新增 O(k) 边和 O(√k) 变量。求解时间与空间 O(V+E)，含辅助点和边。
- **限制**　±i 表示变量 i 为真、假。重复文字按出现次数计。总变量数 ≤ INT32_MAX/2，边数 ≤ INT32_MAX。
- **接口**　TwoSat(n) 提供 add_or(x,y)、imply(x,y)、force(x)、at_most_one(a)。new_variable(k) 连续增添 k 个变量，默认一个，返回首编号。solve() 返回原变量赋值或 nullopt。
- **思路**　互斥组排成接近正方形的矩形，每个真文字推出其行、列为真。两个方向分别递归互斥，故至多一个格子为真。小组直接连边。
- **推导**　用 imply 同时连蕴含与逆否边，arc 只连单弧。正反文字同属一个分量则无解，辅助变量也要检查。否则取分量号较小的一侧为真。solve 只推进表头副本，允许追加约束后重算。
- **测试**　[graph_directed](tests/graph_directed.cpp) · [graph_sat_products](tests/graph_sat_products.cpp)
- **整题**　[graph_colored_matching](examples/graph_colored_matching.cpp) · [graph_coprime_cards](examples/graph_coprime_cards.cpp) · [graph_group_sat](examples/graph_group_sat.cpp) · [graph_spaced_cover](examples/graph_spaced_cover.cpp)

```cpp
// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

// 正负 i 分别表示变量 i 为真、为假，辅助变量和原变量共用编号。
struct TwoSat {
    int n;
    vector<int32_t> head{0};
    vector<array<int32_t, 2>> edges{{}};

    TwoSat(int n) : n(n) { new_variable(n); }
    // 连续添加 k 个变量，返回第一个的编号。
    int new_variable(int k = 1) {
        int p = ssize(head) / 2;
        if (k < 0 || k > INT32_MAX / 2 - p) throw length_error("TwoSat");
        head.resize(2 * (p + k) + 1);
        return p + 1;
    }
    static int id(int x) { return 2 * abs(x) - (x < 0); }
    void arc(int x, int y) {
        if (ssize(edges) > INT32_MAX) throw length_error("TwoSat");
        int u = id(x);
        edges.push_back({(int32_t)id(y), head[u]});
        head[u] = ssize(edges) - 1;
    }
    void imply(int x, int y) {
        arc(x, y);
        arc(-y, -x);
    }
    void add_or(int x, int y) { imply(-x, y); }
    void force(int x) { arc(-x, x); }

    // 格子唯一由行列确定。两个轴各限制至多选一。
    template <class A = vector<int>> void at_most_one(const A& a) {
        int m = a.size();
        if (m <= 7) {
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < i; ++j) imply(a[i], -a[j]);
            return;
        }
        int w = ceil(sqrt(m)), h = (m + w - 1) / w;
        int col = new_variable(w + h), row = col + w;
        for (int i = 0; i < m; ++i) {
            imply(a[i], col + i % w);
            imply(a[i], row + i / w);
        }
        at_most_one(views::iota(col, row));
        at_most_one(views::iota(row, row + h));
    }

    optional<vector<int>> solve() const {
        auto [cnt, c] = scc_ids<int32_t>(ssize(head) - 1, [&, p = head](int u) mutable {
            auto [v, i] = edges[p[u]];
            p[u] = i;
            return v;
        });
        vector<int> a(n + 1);
        for (int i = 1; 2 * i < ssize(head); ++i) {
            if (c[2 * i] == c[2 * i - 1]) return nullopt;
            if (i <= n) a[i] = c[2 * i] < c[2 * i - 1];
        }
        return a;
    }
};

signed main() {
    TwoSat sat(3);
    sat.add_or(1, 2);
    sat.at_most_one({1, 2, -3});
    auto x = sat.solve();
}
```

<a id="a108"></a>

### 03.27　欧拉路径与回路

[`graph/euler_path.hpp`](algo/graph/euler_path.hpp) · 45 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　构造经过每条边恰好一次的有向或无向轨迹。
- **复杂度**　时间和空间 O(n+m)。
- **限制**　边表无占位，按输入从 1 编号，允许自环和重边。无边时有点就返回点 1，n=0 则两表都空。
- **接口**　euler_path(n,edges,directed,circuit) 两个开关默认关闭。无解返回 nullopt，否则 vertices、edges 为依次经过的点和边列表，负边号表示逆方向。
- **思路**　点数组暂存正边后继，负边号记反向。取边后原槽记录已走。边数组前端作栈，后端倒填退栈序。检查用边数后由边序恢复点列。
- **推导**　有向图只需核对出入差正部之和，无向图取出入差的奇偶。度数合格的各分量不一定连通。游走完成后若没有填满整张边表，仍须判无解。
- **测试**　[graph_undirected](tests/graph_undirected.cpp) · [graph_walks](tests/graph_walks.cpp)
- **整题**　[graph_cyclic_words](examples/graph_cyclic_words.cpp) · [graph_euler](examples/graph_euler.cpp) · [graph_necklace](examples/graph_necklace.cpp) · [graph_neighbors](examples/graph_neighbors.cpp)

```cpp
struct EulerPath {
    vector<int> vertices, edges; // 负边号表示逆向走无向边
};
inline optional<EulerPath> euler_path(int n, const vector<array<int, 2>>& edges,
                                      bool directed = false, bool circuit = false) {
    int m = ssize(edges);
    if (!m) return EulerPath{vector<int>(n > 0, 1), {}};
    EulerPath a{vector<int>(m + 1), vector<int>(m)};
    vector<int> head(n + 1), d(n + 1), rev(directed ? 0 : m + 1);
    auto next = [&](int e) -> int& { return e > 0 ? a.vertices[e] : rev[-e]; };
    for (int i = 1; i <= m; ++i) {
        auto [u, v] = edges[i - 1];
        next(i) = exchange(head[u], i);
        if (!directed) next(-i) = exchange(head[v], -i);
        ++d[u];
        --d[v];
    }
    int u = edges[0][0], odd = 0;
    for (int v = 1; v <= n; ++v) {
        int k = directed ? max(0LL, d[v]) : d[v] & 1;
        if (k) u = v;
        if ((odd += k) > (circuit ? 0 : 2 - directed)) return nullopt;
    }
    // 边表前端暂作栈，后端放成品。点表暂作正向后继表。
    int k = 0, r = m;
    while (k || head[u]) {
        if (int e = head[u]) {
            head[u] = exchange(next(e), m + 1);
            if (!directed && next(-e) == m + 1) continue;
            a.edges[k++] = e;
            u = edges[abs(e) - 1][e > 0];
        } else {
            e = a.edges[--r] = a.edges[--k];
            u = edges[abs(e) - 1][e < 0];
        }
    }
    if (r) return nullopt;
    a.vertices[0] = u;
    for (int e : a.edges) a.vertices[++r] = edges[abs(e) - 1][e > 0];
    return a;
}

signed main() {
    auto trail = euler_path(2, {{1, 2}, {2, 1}}, true, true);
}
```

<a id="a109"></a>

### 03.28　无向三元环计数

[`graph/triangles.hpp`](algo/graph/triangles.hpp) · 63 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计两两相邻的三个不同顶点构成的无序三元组。
- **复杂度**　时间 O(n+m√(m+1))，空间 O(n+m)。m 含重复边。
- **限制**　无向边列表，忽略自环及重复边，计数须能存入 int。
- **接口**　count_triangles(n,edges) 返回三元环数量。
- **思路**　稀图按原始度数和编号定向，负时间戳原地去重，正时间戳数两步路径。密图去掉孤点后以位图求交。
- **推导**　先用含重边的度数定向。原度至多 √(2m) 的点出度自然受限，其余点只能指向至多 √(2m) 个度数更大或相等的不同点。负戳去重后才枚举两步路径。
- **测试**　[graph_undirected](tests/graph_undirected.cpp) · [graph_walks](tests/graph_walks.cpp)

```cpp
inline int count_triangles(int n, const vector<array<int, 2>>& edges) {
    int active = 0;
    vector<int> d(n + 1);
    for (auto [u, v] : edges)
        if (u != v) {
            active += !d[u]++;
            active += !d[v]++;
        }
    if (ssize(edges) >= active * (i128)active / 16) {
        n = 0;
        for (int& x : d)
            if (x) x = ++n;

        int k = n / 64 + 1, ans = 0;
        vector<u64> a((n + 1) * k);
        for (auto [u, v] : edges)
            if (u != v) {
                u = d[u];
                v = d[v];
                if (u > v) swap(u, v);
                a[u * k + v / 64] |= 1ULL << (v & 63);
            }
        for (int i = 1; i <= n; ++i)
            for (int j = i / 64; j < k; ++j)
                for (u64 w = a[i * k + j]; w; w &= w - 1) {
                    int v = 64 * j + countr_zero(w);
                    for (int b = j; b < k; ++b)
                        ans += popcount(a[i * k + b] & a[v * k + b]);
                }
        return ans;
    }
    vector<int> p(n + 2);
    auto first = [&](int u, int v) { return pair{d[u], u} < pair{d[v], v} ? u : v; };
    for (auto [u, v] : edges)
        if (u != v) ++p[first(u, v)];
    partial_sum(p.begin(), p.end(), p.begin());
    vector<int> a(p.back());
    for (auto [u, v] : edges)
        if (u != v) {
            int z = first(u, v);
            a[--p[z]] = u ^ v ^ z;
        }
    // 唯有邻接表中出现过的点会被查，其度数已被去重时的负戳覆盖。
    int k = 0;
    for (int u = 1; u <= n; ++u)
        for (int j = exchange(p[u], k); j < p[u + 1]; ++j)
            if (d[a[j]] != -u) {
                d[a[j]] = -u;
                a[k++] = a[j];
            }
    p[n + 1] = k;
    int ans = 0;
    for (int u = 1; u <= n; ++u) {
        for (int i = p[u]; i < p[u + 1]; ++i) d[a[i]] = u;
        for (int i = p[u]; i < p[u + 1]; ++i)
            for (int j = p[a[i]]; j < p[a[i] + 1]; ++j) ans += d[a[j]] == u;
    }
    return ans;
}

signed main() {
    int count = count_triangles(3, {{1, 2}, {2, 3}, {3, 1}});
}
```

<a id="a110"></a>

### 03.29　线段树优化建图

[`graph/segment_graph.hpp`](algo/graph/segment_graph.hpp) · 59 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　压缩点到区间、区间到点及区间到区间的同权有向边。
- **复杂度**　初始时间与空间 O(n)。每次连边均摊时间和新增空间 O(log(n+1))。
- **限制**　原点及闭区间下标均从 1 开始，最短路算法需适配边权。
- **接口**　SegmentGraph(n) 提供 g、to_range(u,l,r,w)、from_range(l,r,v,w)、add(l1,r1,l2,r2,w)。
- **思路**　双向线段树共用原点叶子，用下标直接得到内部编号。任一端能用单个节点表示就直接连向另一端，否则加中转点并精确预留出度。
- **推导**　非满树仍使用叶子 [n,2n)。整区间可用根。其余整块须看叶子编号 l+n−1 是否对齐。中转点的出度等于目标区间分解后的块数，区间较小时可省去 reserve 和它前面的计数。
- **测试**　[graph_directed](tests/graph_directed.cpp) · [graph_replace](tests/graph_replace.cpp)
- **整题**　[graph_segment_paths](examples/graph_segment_paths.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

inline void segment_nodes(int n, int l, int r, auto visit) {
    if (n && l == 1 && r == n) {
        visit(1);
        return;
    }
    for (l += n - 1, r += n; l < r; l /= 2, r /= 2) {
        if (l & 1) visit(l++);
        if (r & 1) visit(--r);
    }
}
struct SegmentGraph {
    int n;
    WeightedGraph g;
    // [n,2n) 两侧共用叶子。内部上行、下行编号各占 n−1 个。
    int up(int i) const { return i < n ? n + i : i - n + 1; }
    int down(int i) const { return i < n ? 2 * n - 1 + i : i - n + 1; }

    explicit SegmentGraph(int n) : n(n), g(max(1LL, 3 * n - 1)) {
        for (int i = 1; i < n; ++i) {
            g[down(i)] = {{down(2 * i), 0}, {down(2 * i + 1), 0}};
            for (int j : {2 * i, 2 * i + 1}) g[up(j)].emplace_back(up(i), 0);
        }
    }
    void from_range(int l, int r, int v, int w) {
        segment_nodes(n, l, r, [&](int i) { g[up(i)].emplace_back(v, w); });
    }
    void to_range(int u, int l, int r, int w) {
        segment_nodes(n, l, r, [&](int i) { g[u].emplace_back(down(i), w); });
    }
    void add(int l, int r, int a, int b, int w) {
        if (l > r || a > b) return;
        auto one = [&](int l, int r) {
            if (l == 1 && r == n) return 1LL;
            int x = l + n - 1, d = r - l + 1;
            return has_single_bit((u64)d) && !(x & (d - 1)) ? x / d : 0LL;
        };
        if (int i = one(l, r)) return to_range(up(i), a, b, w);
        if (int i = one(a, b)) return from_range(l, r, down(i), w);
        int v = g.size();
        // 从最高不同位劈开，左右两半的置位数恰为规范块数。
        int x = a + n - 1, y = b + n;
        u64 h = bit_floor((u64)(x ^ (y - 1)));
        int mid = (y - 1) & -h;
        g.emplace_back().reserve(popcount((u64)(mid - x)) + popcount((u64)(y - mid)));
        from_range(l, r, v, w);
        to_range(v, a, b, 0);
    }
};

signed main() {
    SegmentGraph t(5);
    t.add(1, 2, 4, 5, 3);
}
```

<a id="a111"></a>

### 03.30　区间蕴含与 2-SAT

[`graph/range_sat.hpp`](algo/graph/range_sat.hpp) · 122 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　压缩“某个文字为真则一段文字同时为真”的约束。
- **复杂度**　初始化摊还时间与新增空间 O(n)，单次约束摊还时间与新增空间 O(log(n+1))，求解另计。
- **限制**　文字数组从 1 开始，符号与 TwoSat 一致。左值复制，右值可移动。空区间不连边，求解器须始终存活。
- **接口**　RangeSat ranges(sat,a) 建树，ranges.imply(x,l,r) 加入区间蕴含，最后调用 sat.solve()。
- **思路**　叶子放在 [n,2n)，内部点一次取得连续编号。由父节点蕴含两个儿子，用迭代分解只连完全落在查询区间内的节点。
- **推导**　n 非 2 的幂时根下的叶序可能绕回开头。直接按叶下标分解，只有整对相邻区间都在询问内时才向上合并，不会误取跨边界的一段。
- **测试**　[graph_directed](tests/graph_directed.cpp) · [graph_sat_products](tests/graph_sat_products.cpp)

```cpp
// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

// 正负 i 分别表示变量 i 为真、为假，辅助变量和原变量共用编号。
struct TwoSat {
    int n;
    vector<int32_t> head{0};
    vector<array<int32_t, 2>> edges{{}};

    TwoSat(int n) : n(n) { new_variable(n); }
    // 连续添加 k 个变量，返回第一个的编号。
    int new_variable(int k = 1) {
        int p = ssize(head) / 2;
        if (k < 0 || k > INT32_MAX / 2 - p) throw length_error("TwoSat");
        head.resize(2 * (p + k) + 1);
        return p + 1;
    }
    static int id(int x) { return 2 * abs(x) - (x < 0); }
    void arc(int x, int y) {
        if (ssize(edges) > INT32_MAX) throw length_error("TwoSat");
        int u = id(x);
        edges.push_back({(int32_t)id(y), head[u]});
        head[u] = ssize(edges) - 1;
    }
    void imply(int x, int y) {
        arc(x, y);
        arc(-y, -x);
    }
    void add_or(int x, int y) { imply(-x, y); }
    void force(int x) { arc(-x, x); }

    // 格子唯一由行列确定。两个轴各限制至多选一。
    template <class A = vector<int>> void at_most_one(const A& a) {
        int m = a.size();
        if (m <= 7) {
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < i; ++j) imply(a[i], -a[j]);
            return;
        }
        int w = ceil(sqrt(m)), h = (m + w - 1) / w;
        int col = new_variable(w + h), row = col + w;
        for (int i = 0; i < m; ++i) {
            imply(a[i], col + i % w);
            imply(a[i], row + i / w);
        }
        at_most_one(views::iota(col, row));
        at_most_one(views::iota(row, row + h));
    }

    optional<vector<int>> solve() const {
        auto [cnt, c] = scc_ids<int32_t>(ssize(head) - 1, [&, p = head](int u) mutable {
            auto [v, i] = edges[p[u]];
            p[u] = i;
            return v;
        });
        vector<int> a(n + 1);
        for (int i = 1; 2 * i < ssize(head); ++i) {
            if (c[2 * i] == c[2 * i - 1]) return nullopt;
            if (i <= n) a[i] = c[2 * i] < c[2 * i - 1];
        }
        return a;
    }
};

// 叶子为 a[1..n]，内部节点 i 的文字编号是 base+i。
struct RangeSat {
    TwoSat& sat;
    vector<int> a;
    int n, base;

    RangeSat(TwoSat& s, vector<int> v)
        : sat(s), a(move(v)), n(max<int>(0, ssize(a) - 1)),
          base(s.new_variable(max(0LL, n - 1)) - 1) {
        for (int i = 2; i < 2 * n; ++i) sat.imply(base + i / 2, id(i));
    }
    int id(int i) const { return i < n ? base + i : a[i - n + 1]; }
    void imply(int x, int l, int r) {
        for (l += n - 1, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) sat.imply(x, id(l++));
            if (r & 1) sat.imply(x, id(--r));
        }
    }
};

signed main() {
    TwoSat sat(3);
    RangeSat ranges(sat, {0, -1, -2, -3});
    ranges.imply(1, 2, 3);
}
```

<a id="a112"></a>

### 03.31　分块稀疏表优化建图

[`graph/sparse_graph.hpp`](algo/graph/sparse_graph.hpp) · 66 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在频繁的区间到区间同权连边中减少单次建边数量。
- **复杂度**　初始化时间与空间 O(n log log(n+4))，每次连边均摊时间与新增空间 O(1)，至多八条弧。
- **限制**　区间非空且为 1 起始闭区间。适用于可达性和最短路，重叠覆盖不适合直接数路径。
- **接口**　SparseGraph(n) 提供 g，add(l1,r1,l2,r2,w) 添加从第一区间到第二区间的有向边。
- **思路**　B 为不超过 n 的二进制位数的最大 2 的幂。短段保留所有起点，长段只建对齐整块的区间。两端若已相接就结束，否则中部用两个幂长段覆盖。
- **推导**　长段未对齐的端点各取一个 B 长段，取了 p 段且 pB 足够时中间无需再连。否则对齐后的内部必非空。两端覆盖数各至多四，直接连边与加中转点两法取弧数较少者。
- **测试**　[graph_directed](tests/graph_directed.cpp) · [graph_replace](tests/graph_replace.cpp)

```cpp
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

// 短区间建全部 ST。长区间两端各取 B，内部只保留整块 ST。
struct SparseGraph {
    WeightedGraph g;
    vector<int> base{0};
    int B, H;
    int step(int k) const { return k > H ? B : 1; }
    int id(int k, int l, int d) const {
        return k ? base[k] + 2 * ((l - 1) >> (k > H ? H : 0)) + d : l;
    }

    explicit SparseGraph(int n)
        : B(max(1u, bit_floor((unsigned)bit_width((u64)n)))), H(bit_width((u64)B) - 1) {
        int z = n + 1;
        for (int k = 1; (1LL << k) <= n; ++k)
            base.push_back(z), z += 2 * ((n - (1LL << k)) / step(k) + 1);
        g.resize(z);
        for (int k = 1; k < ssize(base); ++k) {
            int h = 1LL << (k - 1);
            for (int l = 1; l + 2 * h - 1 <= n; l += step(k)) {
                int u = id(k, l, 0);
                for (int i : {l, l + h}) g[id(k - 1, i, 0)].emplace_back(u, 0);
                g[u + 1] = {{id(k - 1, l, 1), 0}, {id(k - 1, l + h, 1), 0}};
            }
        }
    }
    void add(int l, int r, int a, int b, int w) {
        auto cover = [&](int l, int r, int d, int* list) {
            int p = 0;
            if (r - l >= B) {
                int x = ((l + B - 2) & -B) + 1, y = r & -B;
                if (l < x) list[p++] = id(H, l, d);
                if (y < r) list[p++] = id(H, r - B + 1, d);
                if (p * B >= r - l + 1) return p;
                l = x, r = y;
            }

            int k = bit_width((u64)(r - l + 1)) - 1;
            list[p++] = id(k, l, d);
            int i = r + 1 - (1LL << k);
            if (i > l) list[p++] = id(k, i, d);
            return p;
        };
        int x[4], y[4], p = cover(l, r, 0, x), q = cover(a, b, 1, y);
        // 两边至多各四段。比较直接连边和通过一个中转点所需的弧数。
        if (p * q <= p + q) {
            for (int i = 0; i < p; ++i)
                for (int j = 0; j < q; ++j) g[x[i]].emplace_back(y[j], w);
        } else {
            int u = g.size();
            g.emplace_back().reserve(q);
            for (int i = 0; i < p; ++i) g[x[i]].emplace_back(u, w);
            for (int i = 0; i < q; ++i) g[u].emplace_back(y[i], 0);
        }
    }
};

signed main() {
    SparseGraph t(5);
    t.add(2, 4, 1, 5, 6);
}
```

<a id="a113"></a>

### 03.32　二分图染色

[`graph/bipartite_coloring.hpp`](algo/graph/bipartite_coloring.hpp) · 35 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　判定无向图能否二染色并给出一组颜色。
- **复杂度**　均摊时间 O((n+m)α(n))，除输出外递归栈 O(log(n+1))。
- **限制**　边表不占位。允许多连通块、孤立点和重边，自环必无解。
- **接口**　bipartite_coloring(n,edges) 返回可空颜色数组。各分量最小编号点取 1，另一侧取 2。
- **思路**　有符号父指针记录同色或异色。按点号输出时，首次遇到的分量把根接到当前点，查找遇已填前缀即停。
- **推导**　父指针符号相乘得到整条路径的颜色关系。每个根存 n 加集合大小。转为颜色时，先用第一个出现的点代替旧根，之后已填前缀直接给出绝对颜色。
- **测试**　[graph_coloring_match](tests/graph_coloring_match.cpp) · [graph_undirected](tests/graph_undirected.cpp)

```cpp
inline optional<vector<int>> bipartite_coloring(int n,
                                                const vector<array<int, 2>>& edges) {
    vector<int> p(n + 1, n + 1);
    int i = 0;
    // 正负父点表示同色或异色，根存 n 加集合大小。已填好的前缀也可作根。
    auto find = [&](auto&& self, int x) -> int {
        int u = abs(x);
        if (u < i || p[u] > n) return x;
        p[u] = self(self, p[u]);
        return x < 0 ? -p[u] : p[u];
    };
    for (auto [u, v] : edges) {
        int a = find(find, u), b = find(find, v);
        if (a == b) return nullopt;
        if (a == -b) continue;
        u = abs(a), v = abs(b);
        if (p[u] > p[v]) swap(u, v);
        p[v] += p[u] - n;
        p[u] = (a < 0) == (b < 0) ? -v : v;
    }
    p[0] = 0;
    for (i = 1; i <= n; ++i) {
        int x = find(find, i);
        if (abs(x) >= i) {
            p[abs(x)] = x < 0 ? -i : i;
            p[i] = 1;
        } else
            p[i] = x < 0 ? 3 - p[-x] : p[x];
    }
    return p;
}

signed main() {
    auto color = bipartite_coloring(3, {{1, 2}, {2, 3}});
}
```

<a id="a114"></a>

### 03.33　二分图最大匹配

[`graph/matching.hpp`](algo/graph/matching.hpp) · 54 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求二分图最大匹配并恢复左右对应关系。
- **复杂度**　两侧各 n、m 点，共 e 条边，最大匹配数 k。时间 O(n+m+e√(k+1))，空间 O(n+m+e)。
- **限制**　两侧分别从 1 编号，边表为 (左点,右点)。
- **接口**　BipartiteMatching(n,m,edges) 提供匹配数 size 以及 left、right 两个数组，0 表示未匹配。
- **思路**　贪心时统计行长和非空行。多源分层找一组极大的、点不相交的最短增广路，队列复用为栈，负层号改作扫描游标。
- **推导**　把未配的右点统一指向 0。队列首次看到 0 时，通往它的最短路上的所有左点都已入队。已翻转的右点只会指向用过的左点，负层号可以直接销毁。
- **测试**　[graph_matching](tests/graph_matching.cpp)

```cpp
struct BipartiteMatching {
    int size = 0;
    vector<int> left, right;
    BipartiteMatching(int n, int m, const vector<array<int, 2>>& edges)
        : left(n + 1), right(m + 1) {
        vector<int> b(n + 2), rows;
        for (auto [u, v] : edges) {
            if (!b[u]++) rows.push_back(u);
            if (!left[u] && !right[v]) left[u] = v, right[v] = u, ++size;
        }
        int bound = min<int>(m, rows.size());
        if (size == bound) return;
        partial_sum(b.begin(), b.end(), b.begin());
        vector<int> a(edges.size()), q, d(n + 1);
        for (auto [u, v] : edges) a[--b[u]] = v;
        while (size < bound) {
            q.clear();
            d[0] = 0;
            for (int u : rows)
                if ((d[u] = left[u] ? 0 : -1)) q.push_back(u);
            for (int j = 0; j < ssize(q) && !d[0]; ++j) {
                int u = q[j];
                for (int i = b[u]; i < b[u + 1]; ++i)
                    if (int w = right[a[i]]; !d[w]) d[w] = d[u] - 1, q.push_back(w);
            }
            if (!d[0]) break;
            // 负层号首次入栈时改作非负游标。0 号左点代表任意空闲右点。
            for (int s : rows)
                if (!left[s]) {
                    q.assign(1, s);
                    while (!q.empty()) {
                        int u = q.back(), &i = d[u];
                        if (i < 0) i = b[u];
                        if (i == b[u + 1])
                            q.pop_back();
                        else if (int v = a[i++]; d[right[v]] == -ssize(q) - 1) {
                            if (right[v])
                                q.push_back(right[v]);
                            else {
                                ++size;
                                for (int x : q | views::reverse)
                                    right[v] = x, swap(left[x], v);
                                q.clear();
                            }
                        }
                    }
                }
        }
    }
};

signed main() {
    BipartiteMatching match(2, 2, {{1, 2}, {2, 1}});
}
```

<a id="a115"></a>

### 03.34　Dinic 最大流与最小割

[`graph/dinic.hpp`](algo/graph/dinic.hpp) · 93 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求有向网络最大流，读取每条边的流量及最小割源侧。
- **复杂度**　一般时间 O(n+n²m)，单位二分网络 O((n+m)√n)，空间 O(n+m)。
- **限制**　源汇不同，容量非负。点号、残量弧号不超 INT32_MAX。单次增量不超 limit，可分批。支持自环、重边和反向原边。
- **接口**　Dinic(n) 的 add_edge(u,v,c) 返回 1 起的边号，edge(id) 含 from、to、capacity、flow。max_flow(s,t,limit) 返回本次增量，min_cut(s) 标记残量可达点。
- **思路**　由汇到源反向分层，层内按队列前送。不可再送的点沿本轮收到的入流退还余量。取最小割前须确认没有增广路。
- **推导**　冻结点在本轮层图中不能再到达汇。只按本轮贡献退还，不能撤掉旧逆残量。最大流后，沿正残量从源点可达的集合为最小割源侧。限流提前结束时须先检查汇点不可达。
- **测试**　[graph_dinic](tests/graph_dinic.cpp) · [graph_flow](tests/graph_flow.cpp)

```cpp
struct Dinic {
    struct Arc {
        int32_t to, next;
        int cap;
    };
    struct Edge {
        int from, to, capacity, flow;
    };
    int n;
    vector<int32_t> head;
    vector<Arc> arc{{}, {}};
    explicit Dinic(int n) : n(n) {
        if (n > INT32_MAX) throw length_error("Dinic");
        head.resize(n + 1);
    }
    int edge_count() const { return ssize(arc) / 2 - 1; }
    int add_edge(int u, int v, int cap) {
        if (ssize(arc) >= INT32_MAX) throw length_error("Dinic");
        arc.push_back({(int32_t)v, exchange(head[u], ssize(arc)), cap});
        arc.push_back({(int32_t)u, exchange(head[v], ssize(arc)), 0});
        return edge_count();
    }
    Edge edge(int id) const {
        auto a = arc[2 * id], b = arc[2 * id + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }
    // 只清残量，删带流边须另行恢复守恒。
    void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

    template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const {
        vector<T> d(n + 1);
        vector<int32_t> q{(int32_t)s};
        d[s] = 1;
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = head[u]; i; i = arc[i].next) {
                int v = arc[i].to;
                if (d[v] || !arc[i ^ backward].cap) continue;
                d[v] = stop ? d[u] + 1 : 1;
                if (v == stop) return d;
                q.push_back(v);
            }
        }
        return d;
    }
    vector<char> min_cut(int s, bool backward = false) const {
        return bfs<char>(s, backward);
    }

    // 层次 DAG 上前送预流。出弧用尽即冻结，沿本轮入弧退还余量。
    int max_flow(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return 0;
        vector<int> x(n + 1);
        x[s] = limit;
        while (x[s]) {
            auto d = bfs(t, true, s);
            if (!d[s]) break;
            auto cur = head;
            vector<int> sent(edge_count() + 1);
            deque<int32_t> q{(int32_t)s};
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                while (x[u] && cur[u]) {
                    bool back = cur[u] < 0;
                    int i = abs(cur[u]), v = arc[i].to;
                    int f = back ? (d[v] == d[u] + 1 ? sent[i / 2] : 0)
                                 : (d[v] == d[u] - 1 && cur[v] > 0 ? arc[i].cap : 0);
                    if (f) {
                        f = min(f, x[u]);
                        if (!x[v] && v != t) q.push_back(v);
                        x[u] -= f;
                        x[v] += f;
                        arc[i].cap -= f;
                        arc[i ^ 1].cap += f;
                        sent[i / 2] += back ? -f : f;
                        if (!x[u]) break;
                    }
                    cur[u] = back ? -arc[i].next : arc[i].next;
                    if (!cur[u] && u != s) cur[u] = -head[u];
                }
            }
        }
        return x[t];
    }
};

signed main() {
    Dinic f(3);
    f.add_edge(1, 2, 4);
    f.add_edge(2, 3, 3);
    cout << f.max_flow(1, 3);
}
```

<a id="a116"></a>

### 03.35　最小点覆盖与二分图博弈

[`graph/bipartite_cover.hpp`](algo/graph/bipartite_cover.hpp) · 86 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求二分图的最小点覆盖及每个最大匹配中必定被匹配的点。
- **复杂度**　两侧各 n、m 点，共 e 条边，最大匹配数 k。时间 O(n+m+e√(k+1))，空间 O(n+m+e)。
- **限制**　输入左右点数和按两侧分别编号的边表。
- **接口**　BipartiteCover(l,r,edges) 的 size 为最大匹配数。left、right 标记一个最小点覆盖，required_left、required_right 标记所有最大匹配都匹配的点。
- **思路**　从空闲左点沿任意边再沿匹配边回到左侧，不能到达的左点必配。右侧同理。每条匹配边选必配左端，否则选右端。
- **推导**　两组最大匹配的对称差由偶交错路和偶环组成。能从左侧自由点沿偶交错路到达的点，恰好能在某个最大匹配中空闲。选其余左点和可达的右点，恰覆盖每条匹配边一次。
- **测试**　[graph_matching](tests/graph_matching.cpp) · [graph_mincut](tests/graph_mincut.cpp)
- **整题**　[graph_grid_game](examples/graph_grid_game.cpp)

```cpp
struct BipartiteMatching {
    int size = 0;
    vector<int> left, right;
    BipartiteMatching(int n, int m, const vector<array<int, 2>>& edges)
        : left(n + 1), right(m + 1) {
        vector<int> b(n + 2), rows;
        for (auto [u, v] : edges) {
            if (!b[u]++) rows.push_back(u);
            if (!left[u] && !right[v]) left[u] = v, right[v] = u, ++size;
        }
        int bound = min<int>(m, rows.size());
        if (size == bound) return;
        partial_sum(b.begin(), b.end(), b.begin());
        vector<int> a(edges.size()), q, d(n + 1);
        for (auto [u, v] : edges) a[--b[u]] = v;
        while (size < bound) {
            q.clear();
            d[0] = 0;
            for (int u : rows)
                if ((d[u] = left[u] ? 0 : -1)) q.push_back(u);
            for (int j = 0; j < ssize(q) && !d[0]; ++j) {
                int u = q[j];
                for (int i = b[u]; i < b[u + 1]; ++i)
                    if (int w = right[a[i]]; !d[w]) d[w] = d[u] - 1, q.push_back(w);
            }
            if (!d[0]) break;
            // 负层号首次入栈时改作非负游标。0 号左点代表任意空闲右点。
            for (int s : rows)
                if (!left[s]) {
                    q.assign(1, s);
                    while (!q.empty()) {
                        int u = q.back(), &i = d[u];
                        if (i < 0) i = b[u];
                        if (i == b[u + 1])
                            q.pop_back();
                        else if (int v = a[i++]; d[right[v]] == -ssize(q) - 1) {
                            if (right[v])
                                q.push_back(right[v]);
                            else {
                                ++size;
                                for (int x : q | views::reverse)
                                    right[v] = x, swap(left[x], v);
                                q.clear();
                            }
                        }
                    }
                }
        }
    }
};

struct BipartiteCover {
    int size;
    vector<char> left, right, required_left, required_right;
    BipartiteCover(int n, int m, const vector<array<int, 2>>& e)
        : right(m + 1), required_left(n + 1), required_right(m + 1) {
        BipartiteMatching f(n, m, e);
        size = f.size;
        vector<int> next;
        auto mark = [&](int side, auto& mate, auto& rev, auto& req) {
            vector<int> q;
            for (int i = 1; i < ssize(mate); ++i)
                if (mate[i])
                    req[i] = 1;
                else
                    q.push_back(i);
            if (q.empty()) return;
            vector<int> h(mate.size(), -1);
            next.resize(e.size());
            for (int i = 0; i < ssize(e); ++i) next[i] = exchange(h[e[i][side]], i);
            for (int j = 0; j < ssize(q); ++j)
                for (int i = h[q[j]]; i >= 0; i = next[i]) {
                    int v = rev[e[i][!side]];
                    if (req[v]) req[v] = 0, q.push_back(v);
                }
        };
        mark(0, f.left, f.right, required_left);
        mark(1, f.right, f.left, required_right);
        left = required_left;
        for (int v = 1; v <= m; ++v) right[v] = f.right[v] && !left[f.right[v]];
    }
};

signed main() {
    BipartiteCover c(2, 1, {{1, 1}, {2, 1}});
}
```

<a id="a117"></a>

### 03.36　上下界可行流与最大最小流

[`graph/bounded_flow.hpp`](algo/graph/bounded_flow.hpp) · 148 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求无源汇可行循环流，或有源汇网络的最大、最小流值和各边方案。
- **复杂度**　时间 O(n²(n+m))，空间 O(n+m)。
- **限制**　0≤下界≤上界，上界总和不超过 LLONG_MAX。源汇不同。含辅助边的残量弧号和 n+2 均不超 INT32_MAX。
- **接口**　BoundedFlow(n) 用 add_edge(u,v,lo,hi) 加边。circulation()、max_flow(s,t)、min_flow(s,t) 返回可空的 value 和按加边次序从 1 编号的 flow。源汇接口第三参数 true 限制流值非负。
- **思路**　扣下界，固定容量边和自环不入图。以净差总量为限流，补齐后只撤原源汇之间的辅助回边。恢复时按原顺序补回下界。
- **推导**　回边允许两个方向，净流值可以为负。限制非负时只保留汇到源回边，求最小流时退回量不超过当前流值。无需求时下界本身就是可行循环。
- **测试**　[graph_cost](tests/graph_cost.cpp) · [graph_flow_extra](tests/graph_flow_extra.cpp)
- **整题**　[graph_circulation](examples/graph_circulation.cpp)

```cpp
struct Dinic {
    struct Arc {
        int32_t to, next;
        int cap;
    };
    struct Edge {
        int from, to, capacity, flow;
    };
    int n;
    vector<int32_t> head;
    vector<Arc> arc{{}, {}};
    explicit Dinic(int n) : n(n) {
        if (n > INT32_MAX) throw length_error("Dinic");
        head.resize(n + 1);
    }
    int edge_count() const { return ssize(arc) / 2 - 1; }
    int add_edge(int u, int v, int cap) {
        if (ssize(arc) >= INT32_MAX) throw length_error("Dinic");
        arc.push_back({(int32_t)v, exchange(head[u], ssize(arc)), cap});
        arc.push_back({(int32_t)u, exchange(head[v], ssize(arc)), 0});
        return edge_count();
    }
    Edge edge(int id) const {
        auto a = arc[2 * id], b = arc[2 * id + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }
    // 只清残量，删带流边须另行恢复守恒。
    void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

    template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const {
        vector<T> d(n + 1);
        vector<int32_t> q{(int32_t)s};
        d[s] = 1;
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = head[u]; i; i = arc[i].next) {
                int v = arc[i].to;
                if (d[v] || !arc[i ^ backward].cap) continue;
                d[v] = stop ? d[u] + 1 : 1;
                if (v == stop) return d;
                q.push_back(v);
            }
        }
        return d;
    }
    vector<char> min_cut(int s, bool backward = false) const {
        return bfs<char>(s, backward);
    }

    // 层次 DAG 上前送预流。出弧用尽即冻结，沿本轮入弧退还余量。
    int max_flow(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return 0;
        vector<int> x(n + 1);
        x[s] = limit;
        while (x[s]) {
            auto d = bfs(t, true, s);
            if (!d[s]) break;
            auto cur = head;
            vector<int> sent(edge_count() + 1);
            deque<int32_t> q{(int32_t)s};
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                while (x[u] && cur[u]) {
                    bool back = cur[u] < 0;
                    int i = abs(cur[u]), v = arc[i].to;
                    int f = back ? (d[v] == d[u] + 1 ? sent[i / 2] : 0)
                                 : (d[v] == d[u] - 1 && cur[v] > 0 ? arc[i].cap : 0);
                    if (f) {
                        f = min(f, x[u]);
                        if (!x[v] && v != t) q.push_back(v);
                        x[u] -= f;
                        x[v] += f;
                        arc[i].cap -= f;
                        arc[i ^ 1].cap += f;
                        sent[i / 2] += back ? -f : f;
                        if (!x[u]) break;
                    }
                    cur[u] = back ? -arc[i].next : arc[i].next;
                    if (!cur[u] && u != s) cur[u] = -head[u];
                }
            }
        }
        return x[t];
    }
};

struct BoundedFlow {
    struct Result {
        int value;
        vector<int> flow;
    };
    int n;
    vector<array<int, 4>> edges;
    explicit BoundedFlow(int n) : n(n) {}
    int add_edge(int u, int v, int lo, int hi) {
        edges.push_back({u, v, lo, hi});
        return ssize(edges);
    }
    optional<Result> circulation() const { return solve(0, 0, false, false); }
    optional<Result> max_flow(int s, int t, bool nonnegative = false) const {
        return solve(s, t, true, nonnegative);
    }
    optional<Result> min_flow(int s, int t, bool nonnegative = false) const {
        return solve(s, t, false, nonnegative);
    }

    optional<Result> solve(int s, int t, bool largest, bool nonnegative) const {
        Dinic f(n + 2);
        f.arc.reserve(2 * edges.size() + 2 * n + 6);
        vector<int> d(n + 1);
        for (auto [u, v, lo, hi] : edges) {
            if (lo < 0 || lo > hi) return nullopt;
            if (u != v && lo != hi) f.add_edge(u, v, hi - lo);
            d[u] -= lo;
            d[v] += lo;
        }
        int need = 0, value = 0;
        for (int i = 1; i <= n; ++i) {
            if (d[i] > 0) f.add_edge(n + 1, i, d[i]), need += d[i];
            if (d[i] < 0) f.add_edge(i, n + 2, -d[i]);
        }
        if (need) {
            int a = s ? f.add_edge(t, s, LLONG_MAX) : 0;
            int b = s && !nonnegative ? f.add_edge(s, t, LLONG_MAX) : 0;
            if (f.max_flow(n + 1, n + 2, need) != need) return nullopt;
            // 超级源只入不出，超级汇只出不入。仅撤掉源汇之间的辅助边。
            if (a) value += f.edge(a).flow, f.disable(a);
            if (b) value -= f.edge(b).flow, f.disable(b);
        }
        if (s)
            value += largest ? f.max_flow(s, t)
                             : -f.max_flow(t, s, nonnegative ? value : LLONG_MAX);
        vector<int> flow(edges.size() + 1);
        int j = 0;
        for (int i = 1; i <= ssize(edges); ++i) {
            auto [u, v, lo, hi] = edges[i - 1];
            flow[i] = lo + (u != v && lo != hi ? f.edge(++j).flow : 0);
        }
        return Result{value, move(flow)};
    }
};

signed main() {
    BoundedFlow f(2);
    f.add_edge(1, 2, 2, 5);
    auto ans = f.min_flow(1, 2);
}
```

<a id="a118"></a>

### 03.37　最小费用点割

[`graph/vertex_cut.hpp`](algo/graph/vertex_cut.hpp) · 127 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　删除无向图的若干点使源汇不连通，最小化删除费用。
- **复杂度**　时间 O(n²(n+m))，空间 O(n+m)。
- **限制**　端点不同，点费为 0 至 LLONG_MAX。2n 和残量弧号不超 INT32_MAX。默认不删端点，不可割返回空，有限最优值超界抛 overflow_error。
- **接口**　vertex_cut(cost,edges,s,t,allow_ends) 返回可空费用与点集。
- **思路**　拆点弧容量取点费，收缩源邻居的入点和汇邻居的出点。转移容量可取 LLONG_MAX，饱和也不会跨残量源割。
- **推导**　取最短存活路，只会在首尾经过源邻居和汇邻居。若转移弧已送出 LLONG_MAX，尾点的唯一供给弧也饱和。此时尾点只能从该转移弧的头点沿逆弧抵达，所以不会误选转移弧。
- **测试**　[graph_flow](tests/graph_flow.cpp) · [graph_mincut](tests/graph_mincut.cpp)

```cpp
struct Dinic {
    struct Arc {
        int32_t to, next;
        int cap;
    };
    struct Edge {
        int from, to, capacity, flow;
    };
    int n;
    vector<int32_t> head;
    vector<Arc> arc{{}, {}};
    explicit Dinic(int n) : n(n) {
        if (n > INT32_MAX) throw length_error("Dinic");
        head.resize(n + 1);
    }
    int edge_count() const { return ssize(arc) / 2 - 1; }
    int add_edge(int u, int v, int cap) {
        if (ssize(arc) >= INT32_MAX) throw length_error("Dinic");
        arc.push_back({(int32_t)v, exchange(head[u], ssize(arc)), cap});
        arc.push_back({(int32_t)u, exchange(head[v], ssize(arc)), 0});
        return edge_count();
    }
    Edge edge(int id) const {
        auto a = arc[2 * id], b = arc[2 * id + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }
    // 只清残量，删带流边须另行恢复守恒。
    void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

    template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const {
        vector<T> d(n + 1);
        vector<int32_t> q{(int32_t)s};
        d[s] = 1;
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = head[u]; i; i = arc[i].next) {
                int v = arc[i].to;
                if (d[v] || !arc[i ^ backward].cap) continue;
                d[v] = stop ? d[u] + 1 : 1;
                if (v == stop) return d;
                q.push_back(v);
            }
        }
        return d;
    }
    vector<char> min_cut(int s, bool backward = false) const {
        return bfs<char>(s, backward);
    }

    // 层次 DAG 上前送预流。出弧用尽即冻结，沿本轮入弧退还余量。
    int max_flow(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return 0;
        vector<int> x(n + 1);
        x[s] = limit;
        while (x[s]) {
            auto d = bfs(t, true, s);
            if (!d[s]) break;
            auto cur = head;
            vector<int> sent(edge_count() + 1);
            deque<int32_t> q{(int32_t)s};
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                while (x[u] && cur[u]) {
                    bool back = cur[u] < 0;
                    int i = abs(cur[u]), v = arc[i].to;
                    int f = back ? (d[v] == d[u] + 1 ? sent[i / 2] : 0)
                                 : (d[v] == d[u] - 1 && cur[v] > 0 ? arc[i].cap : 0);
                    if (f) {
                        f = min(f, x[u]);
                        if (!x[v] && v != t) q.push_back(v);
                        x[u] -= f;
                        x[v] += f;
                        arc[i].cap -= f;
                        arc[i ^ 1].cap += f;
                        sent[i / 2] += back ? -f : f;
                        if (!x[u]) break;
                    }
                    cur[u] = back ? -arc[i].next : arc[i].next;
                    if (!cur[u] && u != s) cur[u] = -head[u];
                }
            }
        }
        return x[t];
    }
};

inline optional<pair<int, vector<int>>> vertex_cut(const vector<int>& cost,
                                                   const vector<array<int, 2>>& edges,
                                                   int s, int t,
                                                   bool allow_ends = false) {
    if (cost[s] > cost[t]) swap(s, t);
    int n = ssize(cost) - 1;
    vector<int> in(n + 1), out(n + 1);
    iota(in.begin(), in.end(), 0LL);
    iota(out.begin(), out.end(), n);
    out[s] = s;
    out[t] = t;
    // 只保留最后一次进入源邻居、第一次进入汇邻居的片段。
    for (auto [u, v] : edges) {
        if (u == t || v == s) swap(u, v);
        if (u == s) in[v] = s;
        if (v == t) out[u] = t;
    }
    if (in[t] == s) return allow_ends ? optional(pair{cost[s], vector<int>{s}}) : nullopt;
    Dinic f(2 * n);
    for (int i = 1; i <= n; ++i)
        if (i != s && i != t) f.add_edge(in[i], out[i], cost[i]);
    for (auto [u, v] : edges)
        if (u != v) {
            if (out[u] != t && in[v] != s) f.add_edge(out[u], in[v], LLONG_MAX);
            if (out[v] != t && in[u] != s) f.add_edge(out[v], in[u], LLONG_MAX);
        }
    int z = f.max_flow(s, t, allow_ends ? cost[s] : LLONG_MAX);
    if (allow_ends && z == cost[s]) return pair{z, vector<int>{s}};
    // 饱和转移弧的尾点只能经该弧的逆弧抵达，故转移弧不跨源割。
    auto side = f.min_cut(s);
    if (side[t]) throw overflow_error("vertex_cut");
    vector<int> chosen;
    for (int i = 1; i <= n; ++i)
        if (side[in[i]] && !side[out[i]]) chosen.push_back(i);
    return pair{z, move(chosen)};
}

signed main() {
    auto cut = vertex_cut({0, 4, 2, 3}, {{1, 2}, {2, 3}}, 1, 3);
}
```

<a id="a119"></a>

### 03.38　最小割的强制两侧

[`graph/cut_components.hpp`](algo/graph/cut_components.hpp) · 146 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求所有最小割共同的源侧、汇侧，以及其余点的残量强连通分量。
- **复杂度**　最大流后用时 O(n+m)，额外空间 O(n)。
- **限制**　源汇不同，传入相同源汇下完整最大流的残量网络。函数不改网络。
- **接口**　cut_components(f,s,t) 返回分量数 k 和编号数组 id。强制源侧编号 1，强制汇侧编号 k。
- **思路**　虚加每点到源、汇到每点的弧，保持合法割不变。逆拓扑编号使源分量最小、汇分量最大。
- **推导**　最小割源侧恰是包含源、不含汇的残量后继闭集。添加虚弧不改变这些闭集。源能到达的点与源合并，能到达汇的点与汇合并，中间各分量仍保持原可达关系。
- **测试**　[graph_mincut](tests/graph_mincut.cpp)
- **整题**　[graph_lis](examples/graph_lis.cpp)

```cpp
struct Dinic {
    struct Arc {
        int32_t to, next;
        int cap;
    };
    struct Edge {
        int from, to, capacity, flow;
    };
    int n;
    vector<int32_t> head;
    vector<Arc> arc{{}, {}};
    explicit Dinic(int n) : n(n) {
        if (n > INT32_MAX) throw length_error("Dinic");
        head.resize(n + 1);
    }
    int edge_count() const { return ssize(arc) / 2 - 1; }
    int add_edge(int u, int v, int cap) {
        if (ssize(arc) >= INT32_MAX) throw length_error("Dinic");
        arc.push_back({(int32_t)v, exchange(head[u], ssize(arc)), cap});
        arc.push_back({(int32_t)u, exchange(head[v], ssize(arc)), 0});
        return edge_count();
    }
    Edge edge(int id) const {
        auto a = arc[2 * id], b = arc[2 * id + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }
    // 只清残量，删带流边须另行恢复守恒。
    void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

    template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const {
        vector<T> d(n + 1);
        vector<int32_t> q{(int32_t)s};
        d[s] = 1;
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = head[u]; i; i = arc[i].next) {
                int v = arc[i].to;
                if (d[v] || !arc[i ^ backward].cap) continue;
                d[v] = stop ? d[u] + 1 : 1;
                if (v == stop) return d;
                q.push_back(v);
            }
        }
        return d;
    }
    vector<char> min_cut(int s, bool backward = false) const {
        return bfs<char>(s, backward);
    }

    // 层次 DAG 上前送预流。出弧用尽即冻结，沿本轮入弧退还余量。
    int max_flow(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return 0;
        vector<int> x(n + 1);
        x[s] = limit;
        while (x[s]) {
            auto d = bfs(t, true, s);
            if (!d[s]) break;
            auto cur = head;
            vector<int> sent(edge_count() + 1);
            deque<int32_t> q{(int32_t)s};
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                while (x[u] && cur[u]) {
                    bool back = cur[u] < 0;
                    int i = abs(cur[u]), v = arc[i].to;
                    int f = back ? (d[v] == d[u] + 1 ? sent[i / 2] : 0)
                                 : (d[v] == d[u] - 1 && cur[v] > 0 ? arc[i].cap : 0);
                    if (f) {
                        f = min(f, x[u]);
                        if (!x[v] && v != t) q.push_back(v);
                        x[u] -= f;
                        x[v] += f;
                        arc[i].cap -= f;
                        arc[i ^ 1].cap += f;
                        sent[i / 2] += back ? -f : f;
                        if (!x[u]) break;
                    }
                    cur[u] = back ? -arc[i].next : arc[i].next;
                    if (!cur[u] && u != s) cur[u] = -head[u];
                }
            }
        }
        return x[t];
    }
};

// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

// 最大流后，编号 1、k 依次是所有最小割的强制源侧、强制汇侧。
inline auto cut_components(const Dinic& f, int s, int t) {
    auto h = f.head;
    int all = f.n;
    return scc_ids<int32_t>(f.n, [&](int u) -> int {
        if (u == t && all) return all--;
        auto& i = h[u];
        while (i > 0) {
            auto a = f.arc[i];
            i = a.next;
            if (a.cap) return a.to;
        }
        return exchange(i, -1) ? 0 : s;
    });
}

signed main() {
    Dinic f(3);
    f.add_edge(1, 2, 3);
    f.add_edge(2, 3, 2);
    f.max_flow(1, 3);
    auto [k, id] = cut_components(f, 1, 3);
}
```

<a id="a120"></a>

### 03.39　最小割边分类

[`graph/min_cut.hpp`](algo/graph/min_cut.hpp) · 191 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　判断每条有向边在最小割中的可行性与必要性。
- **复杂度**　最大流后时间 O((1+⌈r/64⌉)(n+m))，空间 O(n+m)。r 为待查零边两端不同分量数的较小者。
- **限制**　源汇不同，传入相同源汇下已求得完整最大流的残量网络。
- **接口**　cut_edges(f,s,t) 按边号给出 possible 和 required。
- **思路**　正容量边从小编号到大编号即可入割。零边反序时还须排除可达情形，每批传播 64 个起点或终点。
- **推导**　正容量边至少一个方向有残量。若尾号更小，只可能有反向残量，取尾号以内的分量作源侧即可。零边两侧可能都没有残量，反序时要再检查尾能否到头。必跨要求两端依次属于强制源侧、强制汇侧。
- **测试**　[graph_flow](tests/graph_flow.cpp) · [graph_mincut](tests/graph_mincut.cpp)

```cpp
struct Dinic {
    struct Arc {
        int32_t to, next;
        int cap;
    };
    struct Edge {
        int from, to, capacity, flow;
    };
    int n;
    vector<int32_t> head;
    vector<Arc> arc{{}, {}};
    explicit Dinic(int n) : n(n) {
        if (n > INT32_MAX) throw length_error("Dinic");
        head.resize(n + 1);
    }
    int edge_count() const { return ssize(arc) / 2 - 1; }
    int add_edge(int u, int v, int cap) {
        if (ssize(arc) >= INT32_MAX) throw length_error("Dinic");
        arc.push_back({(int32_t)v, exchange(head[u], ssize(arc)), cap});
        arc.push_back({(int32_t)u, exchange(head[v], ssize(arc)), 0});
        return edge_count();
    }
    Edge edge(int id) const {
        auto a = arc[2 * id], b = arc[2 * id + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }
    // 只清残量，删带流边须另行恢复守恒。
    void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

    template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const {
        vector<T> d(n + 1);
        vector<int32_t> q{(int32_t)s};
        d[s] = 1;
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = head[u]; i; i = arc[i].next) {
                int v = arc[i].to;
                if (d[v] || !arc[i ^ backward].cap) continue;
                d[v] = stop ? d[u] + 1 : 1;
                if (v == stop) return d;
                q.push_back(v);
            }
        }
        return d;
    }
    vector<char> min_cut(int s, bool backward = false) const {
        return bfs<char>(s, backward);
    }

    // 层次 DAG 上前送预流。出弧用尽即冻结，沿本轮入弧退还余量。
    int max_flow(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return 0;
        vector<int> x(n + 1);
        x[s] = limit;
        while (x[s]) {
            auto d = bfs(t, true, s);
            if (!d[s]) break;
            auto cur = head;
            vector<int> sent(edge_count() + 1);
            deque<int32_t> q{(int32_t)s};
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                while (x[u] && cur[u]) {
                    bool back = cur[u] < 0;
                    int i = abs(cur[u]), v = arc[i].to;
                    int f = back ? (d[v] == d[u] + 1 ? sent[i / 2] : 0)
                                 : (d[v] == d[u] - 1 && cur[v] > 0 ? arc[i].cap : 0);
                    if (f) {
                        f = min(f, x[u]);
                        if (!x[v] && v != t) q.push_back(v);
                        x[u] -= f;
                        x[v] += f;
                        arc[i].cap -= f;
                        arc[i ^ 1].cap += f;
                        sent[i / 2] += back ? -f : f;
                        if (!x[u]) break;
                    }
                    cur[u] = back ? -arc[i].next : arc[i].next;
                    if (!cur[u] && u != s) cur[u] = -head[u];
                }
            }
        }
        return x[t];
    }
};

// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

// 最大流后，编号 1、k 依次是所有最小割的强制源侧、强制汇侧。
inline auto cut_components(const Dinic& f, int s, int t) {
    auto h = f.head;
    int all = f.n;
    return scc_ids<int32_t>(f.n, [&](int u) -> int {
        if (u == t && all) return all--;
        auto& i = h[u];
        while (i > 0) {
            auto a = f.arc[i];
            i = a.next;
            if (a.cap) return a.to;
        }
        return exchange(i, -1) ? 0 : s;
    });
}

struct CutEdge {
    bool possible, required;
};

inline vector<CutEdge> cut_edges(const Dinic& f, int s, int t) {
    auto [k, c] = cut_components(f, s, t);
    vector<CutEdge> ans(f.edge_count() + 1);
    vector<int> ask, src(k + 1), dst(k + 1);
    int n = 0, m = 0;
    for (int i = 1; i <= f.edge_count(); ++i) {
        auto [x, y, w, z] = f.edge(i);
        int u = c[x], v = c[y];
        if (u < v)
            ans[i] = {true, u == 1 && v == k};
        else if (!w && 1 < v && v < u && u < k) {
            if (!src[u]) src[u] = ++n;
            if (!dst[v]) dst[v] = ++m;
            ask.push_back(i);
        }
    }
    if (!n) return ans;
    bool back = n > m;
    if (back) swap(src, dst), swap(n, m);
    vector<int32_t> h(f.n + 1);
    fill(dst.begin(), dst.end(), 0);
    for (int i = 1; i <= f.n; ++i) h[i] = exchange(dst[c[i]], i);
    for (int base = 1; base <= n; base += 64) {
        vector<u64> mask(k + 1);
        for (int j = 2; j < k; ++j) {
            int a = back ? j : k + 1 - j, d = src[a] - base;
            if (0 <= d && d < 64) mask[a] |= 1ULL << d;
            if (mask[a])
                for (int u = dst[a]; u; u = h[u])
                    for (int i = f.head[u]; i; i = f.arc[i].next)
                        if (f.arc[i ^ back].cap) mask[c[f.arc[i].to]] |= mask[a];
        }
        for (int i : ask) {
            auto [x, y, w, z] = f.edge(i);
            if (back) swap(x, y);
            int d = src[c[x]] - base;
            if (0 <= d && d < 64) ans[i].possible = !(mask[c[y]] >> d & 1);
        }
    }
    return ans;
}

signed main() {
    Dinic f(2);
    f.add_edge(1, 2, 4);
    f.max_flow(1, 2);
    auto cuts = cut_edges(f, 1, 2);
}
```

<a id="a121"></a>

### 03.40　整数最小费用流

[`graph/integer_cost_flow.hpp`](algo/graph/integer_cost_flow.hpp) · 121 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在上限内先最大化本次流量，再最小化整数费用。
- **复杂度**　本次送出 F 单位，时间 O((F+1)n(n+m))，空间 O(n+m)。
- **限制**　容量为非负整数。求最优流需无负费用环。每轮从源可达的残量简单路径费用及本次总费用须在 i128 内。
- **接口**　MinCostFlow&lt;&gt; f(n)。add_edge(u,v,cap,cost) 返回边号，flow(id) 读边流。send(s,t,limit) 返回可空的本次流量与 i128 费用，默认上限 LLONG_MAX。s=t 或上限非正直接返 (0,0)。
- **思路**　FIFO 分轮松弛，以前驱符号标记在队。零容差下可达负环返回空。连续同价时沿紧边继续增广，迭代避环。只抄整数时到此为止。
- **推导**　正反弧都存原费用。走逆向直接减，避免取反最小值。前驱为零才表示不可达，最大费用仍能作距离。负环检查覆盖所有源可达点，不能到汇就停。
- **测试**　[graph_cost_extra](tests/graph_cost_extra.cpp)

```cpp
struct FlowPrice;
template <class Cost = int> struct MinCostFlow {
    static constexpr bool real = is_floating_point_v<Cost>;
    using Sum = conditional_t<real, long double, i128>;
    using Price = conditional_t<real, FlowPrice, i128>;
    struct Arc {
        int to, cap;
    };
    vector<Sum> cost{0};
    int n;
    Sum eps;
    u128 cap = 1;
    vector<vector<int>> g;
    vector<Arc> arc{{}, {}};
    explicit MinCostFlow(int n, Sum eps = 0) : n(n), eps(eps), g(n + 1) {}
    int add_edge(int u, int v, int c, Sum w) {
        int i = ssize(arc);
        g[u].push_back(i);
        g[v].push_back(i + 1);
        if constexpr (real)
            if (w) cost[0] = max(cost[0], abs(w)), cap += c;
        cost.push_back(w);
        arc.push_back({v, c});
        arc.push_back({u, 0});
        return i / 2;
    }
    int flow(int id) const { return arc[2 * id + 1].cap; }
    optional<pair<int, Sum>> send(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return pair<int, Sum>{};
        if constexpr (real) return Price::send(*this, s, t, limit);
        return solve(s, t, limit, eps, cost);
    }
    template <class C>
    optional<pair<int, C>> solve(int s, int t, int limit, C eps, const vector<C>& price) {
        constexpr bool exact = is_floating_point_v<C>;
        using Label = conditional_t<exact, FlowPrice, i128>;
        int total = 0;
        Label spent{}, last{};
        if constexpr (!exact) last = price[0];
        vector<Label> d(n + 1);
        vector<int> p(n + 1);
        queue<int> q;
        // 正反弧共用原价。逆向在距离上直接做减法，避免取反 i128 最小值。
        auto relax = [&](int u, int i, bool tight) -> int {
            auto [v, cap] = arc[i];
            if (!cap) return 0;
            C w = price[i / 2];
            if constexpr (exact)
                return d[v].relax(d[u], i & 1 ? -w : w, eps, p[v], tight);
            else {
                i128 z;
                if (i & 1 ? __builtin_sub_overflow(d[u], w, &z)
                          : __builtin_add_overflow(d[u], w, &z))
                    return d[u] < 0 ? -1 : 0;
                if (tight) return z == d[v];
                if (p[v] && (z >= d[v] || u128(d[v]) - z <= u128(eps))) return 0;
                d[v] = z;
                return 1;
            }
        };
        while (total < limit) {
            fill(p.begin(), p.end(), 0);
            d[s] = {};
            p[s] = -1;
            q.push(s);
            // p 的负号表示在队中。无可达负环时，第 n 轮不应再有改善。
            for (int r = n; !q.empty(); --r) {
                if (!r) return nullopt;
                for (int k = ssize(q); k; --k) {
                    int u = q.front();
                    q.pop();
                    p[u] = -p[u];
                    for (int i : g[u]) {
                        int v = arc[i].to, ok = relax(u, i, false);
                        if (!ok) continue;
                        if (ok < 0 || u == v) return nullopt;
                        if (p[v] >= 0) q.push(v);
                        p[v] = -i;
                    }
                }
            }
            if (!p[t]) break;
            // 先沿前驱送一条。同价时试送紧路，复用 p 的负号标记当前栈。
            vector<int> cur;
            int before = total, u = t;
            while (u) {
                if (u == t) {
                    int x = limit - total;
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        x = min(x, arc[p[v] = abs(p[v])].cap);
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        arc[p[v]].cap -= x, arc[p[v] ^ 1].cap += x;
                    if ((total += x) == limit || last != d[t]) break;
                    cur.resize(n + 1);
                    p[u = s] = -1;
                } else if (cur[u] == ssize(g[u])) {
                    // 退到源点时，标记 −1 经反弧 0 回到哨兵点。
                    u = arc[(-exchange(p[u], 0)) ^ 1].to;
                } else {
                    int i = g[u][cur[u]], v = arc[i].to;
                    if (p[v] > 0 && relax(u, i, true) > 0)
                        p[v] = -i, u = v;
                    else
                        ++cur[u];
                }
            }
            last = d[t];
            if constexpr (exact)
                last.charge(spent, total - before);
            else
                spent = u128(spent) + u128(total - before) * last;
        }
        return pair{total, C(spent)};
    }
};

signed main() {
    MinCostFlow<> f(2);
    f.add_edge(1, 2, 3, -5);
    auto a = f.send(1, 2, 2);
}
```

<a id="a122"></a>

### 03.41　实数费用扩展

[`graph/min_cost_flow.hpp`](algo/graph/min_cost_flow.hpp) · 268 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　给整数费用流内核补齐实数费用比较和累计，支持大数抵消。
- **复杂度**　本次送出 F 单位，展开至多 K 项。时间 O((F+1)n(n+m)K²)，空间 O(nK+m)。K 受指数范围限制。
- **限制**　有限边价和非负有限 eps。同价批次总量可精确转 long double，最近偶数舍入、保留次正规数，不开 fast-math。残量简单路径、批次费用及各批累计费用绝对值不超过 LDBL_MAX。求最优流需无负费用环，正容差可能制造残量负环。
- **接口**　本段含整数版，已抄整数版时只追加 struct FlowPrice 的定义。MinCostFlow&lt;long double&gt; f(n,eps) 默认 eps=0，此时精确比较二进制值，实际求流遇可达负环返回空。超域可能抛异常，已送流量不回滚。
- **思路**　先试把单价精确缩放到整数，叶端费用可留到最后补。否则按大小保存舍入误差，在阈值附近精算。用 fmal 取回乘积尾项。只用整数费用可省本段。
- **推导**　非零单价缩成零也算失配。无反流的正价自环可跳过，度一端点可移价，首轮同价补送要计入偏移。十进制定点输入宜统一成整数单位。
- **测试**　[graph_cost](tests/graph_cost.cpp) · [graph_cost_extra](tests/graph_cost_extra.cpp)

```cpp
struct FlowPrice;
template <class Cost = int> struct MinCostFlow {
    static constexpr bool real = is_floating_point_v<Cost>;
    using Sum = conditional_t<real, long double, i128>;
    using Price = conditional_t<real, FlowPrice, i128>;
    struct Arc {
        int to, cap;
    };
    vector<Sum> cost{0};
    int n;
    Sum eps;
    u128 cap = 1;
    vector<vector<int>> g;
    vector<Arc> arc{{}, {}};
    explicit MinCostFlow(int n, Sum eps = 0) : n(n), eps(eps), g(n + 1) {}
    int add_edge(int u, int v, int c, Sum w) {
        int i = ssize(arc);
        g[u].push_back(i);
        g[v].push_back(i + 1);
        if constexpr (real)
            if (w) cost[0] = max(cost[0], abs(w)), cap += c;
        cost.push_back(w);
        arc.push_back({v, c});
        arc.push_back({u, 0});
        return i / 2;
    }
    int flow(int id) const { return arc[2 * id + 1].cap; }
    optional<pair<int, Sum>> send(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return pair<int, Sum>{};
        if constexpr (real) return Price::send(*this, s, t, limit);
        return solve(s, t, limit, eps, cost);
    }
    template <class C>
    optional<pair<int, C>> solve(int s, int t, int limit, C eps, const vector<C>& price) {
        constexpr bool exact = is_floating_point_v<C>;
        using Label = conditional_t<exact, FlowPrice, i128>;
        int total = 0;
        Label spent{}, last{};
        if constexpr (!exact) last = price[0];
        vector<Label> d(n + 1);
        vector<int> p(n + 1);
        queue<int> q;
        // 正反弧共用原价。逆向在距离上直接做减法，避免取反 i128 最小值。
        auto relax = [&](int u, int i, bool tight) -> int {
            auto [v, cap] = arc[i];
            if (!cap) return 0;
            C w = price[i / 2];
            if constexpr (exact)
                return d[v].relax(d[u], i & 1 ? -w : w, eps, p[v], tight);
            else {
                i128 z;
                if (i & 1 ? __builtin_sub_overflow(d[u], w, &z)
                          : __builtin_add_overflow(d[u], w, &z))
                    return d[u] < 0 ? -1 : 0;
                if (tight) return z == d[v];
                if (p[v] && (z >= d[v] || u128(d[v]) - z <= u128(eps))) return 0;
                d[v] = z;
                return 1;
            }
        };
        while (total < limit) {
            fill(p.begin(), p.end(), 0);
            d[s] = {};
            p[s] = -1;
            q.push(s);
            // p 的负号表示在队中。无可达负环时，第 n 轮不应再有改善。
            for (int r = n; !q.empty(); --r) {
                if (!r) return nullopt;
                for (int k = ssize(q); k; --k) {
                    int u = q.front();
                    q.pop();
                    p[u] = -p[u];
                    for (int i : g[u]) {
                        int v = arc[i].to, ok = relax(u, i, false);
                        if (!ok) continue;
                        if (ok < 0 || u == v) return nullopt;
                        if (p[v] >= 0) q.push(v);
                        p[v] = -i;
                    }
                }
            }
            if (!p[t]) break;
            // 先沿前驱送一条。同价时试送紧路，复用 p 的负号标记当前栈。
            vector<int> cur;
            int before = total, u = t;
            while (u) {
                if (u == t) {
                    int x = limit - total;
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        x = min(x, arc[p[v] = abs(p[v])].cap);
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        arc[p[v]].cap -= x, arc[p[v] ^ 1].cap += x;
                    if ((total += x) == limit || last != d[t]) break;
                    cur.resize(n + 1);
                    p[u = s] = -1;
                } else if (cur[u] == ssize(g[u])) {
                    // 退到源点时，标记 −1 经反弧 0 回到哨兵点。
                    u = arc[(-exchange(p[u], 0)) ^ 1].to;
                } else {
                    int i = g[u][cur[u]], v = arc[i].to;
                    if (p[v] > 0 && relax(u, i, true) > 0)
                        p[v] = -i, u = v;
                    else
                        ++cur[u];
                }
            }
            last = d[t];
            if constexpr (exact)
                last.charge(spent, total - before);
            else
                spent = u128(spent) + u128(total - before) * last;
        }
        return pair{total, C(spent)};
    }
};

struct FlowPrice {
    using F = long double;
    F h = 0;
    vector<F> t;
    static optional<pair<int, F>> send(auto& f, int s, int t, int limit) {
        bool sink = f.g[s].size() > f.g[t].size();
        u128 q = 1;
        for (int i : f.g[sink ? t : s]) q += f.arc[i ^ sink].cap;
        signed h;
        frexp(f.cost[0], &h);
        int b = h + int64_t(bit_width(min(f.cap, u128(f.n) * min<u128>(limit, q))));
        if (b >= LDBL_MAX_EXP) return f.solve(s, t, limit, f.eps, f.cost);
        int e = min<int>(LDBL_MAX_EXP - 1, min(126, 2 * LDBL_MANT_DIG) - b);
        // 只在每个单价都能精确缩放成整数时共用整数内核。
        F scale = ldexp(1.L, e);
        FlowPrice offset, sum;
        vector<i128> w(f.cost.size());
        for (int i = 1; i < ssize(w); ++i) {
            F x = f.cost[i];
            F y = x * scale;
            int hi = y * 0x1p-63L;
            F r = y - hi * 0x1p63L;
            if ((x && !y) || int64_t(r) != r) {
                int u = f.arc[2 * i + 1].to, v = f.arc[2 * i].to;
                if (u == v && x > 0 && !f.flow(i)) continue;
                if (f.g[u].size() != 1) swap(u, v), x = -x;
                if (f.g[u].size() != 1 || bit_width(u64(limit)) > LDBL_MANT_DIG)
                    return f.solve(s, t, limit, f.eps, f.cost);
                if (u == s || u == t) offset.add(u == s ? x : -x);
            } else
                w[i] = (i128(hi) << 63) + int64_t(r);
        }
        if (offset.h) {
            F k = offset.h * scale;
            w[0] = !k || !offset.t.empty() || k != i128(k) ? i128(1) << 126 : -i128(k);
        }
        i128 tol = f.eps && ilogb(f.eps) + e >= 127 ? numeric_limits<i128>::max()
                                                    : i128(f.eps * scale);
        auto z = f.solve(s, t, limit, tol, w);
        if (!z) return nullopt;
        // 补回整数转浮点的余数，按最近偶数舍入。
        F x = z->second;
        if (offset.h) offset.charge(sum, z->first);
        sum.add(x / scale);
        sum.add(F(z->second - i128(x)) / scale);
        return pair{z->first, F(sum)};
    }
    F diff(const FlowPrice& z, F eps = 0) const {
        F y = z.h;
        // 先减同号的项，过早上溢会掩盖与 eps 的平局。
        if (h > 0 && y < 0) swap(y, eps);
        auto d = *this;
        d.add(-y);
        d.add(-eps);
        for (F x : z.t) d.add(-x);
        return d.h;
    }
    bool operator==(const FlowPrice& z) const { return !diff(z); }
    // 返回就近舍入丢掉的尾项，a + b = 新 a + 返回值。
    static F merge(F& a, F b) {
        if (abs(a) < abs(b)) swap(a, b);
        F c = a + b;
        if (!isfinite(c)) return a = c, 0;
        return b - (c - exchange(a, c));
    }
    void add(F x) {
        if (!x) return;
        // 异号抵消前，先防止最大有限值与同号尾项相加溢出。
        if (!t.empty() && abs(x) == LDBL_MAX && signbit(x) != signbit(h)) add(x /= 2);
        int k = 0;
        for (F y : t)
            if (F e = merge(x, y)) t[k++] = e;
        t.resize(k);
        if (F e = merge(x, h)) t.push_back(e);
        h = x;
        if (!h && !t.empty()) {
            h = t.back();
            t.pop_back();
        }
    }
    int relax(const FlowPrice& a, F w, F eps, bool seen, bool tight) {
        if (t.empty() && a.t.empty()) {
            if (seen && a.h + w > h) return 0;
            F x = w;
            if (!merge(x, a.h) && isfinite(x) && (!seen || !eps || h - x != eps)) {
                if (tight) return x == h;
                if (seen && h - x <= eps) return 0;
                h = x;
                return 1;
            }
        }
        return slow(a, w, eps, seen, tight);
    }
    int slow(const FlowPrice& a, F w, F eps, bool seen, bool tight) {
        // 误差带外可直接判序。带内再用展开精算。
        bool easy = !seen;
        if (seen) {
            auto tail = [](const auto& v) { return v.t.empty() ? 0.L : abs(v.t.back()); };
            F e = 8 * ((abs(h) + abs(a.h) + abs(w) + eps) * LDBL_EPSILON + tail(a) +
                       tail(*this));
            F d = h - a.h - w - (tight ? 0 : eps);
            if (d < -e || (tight && d > e)) return 0;
            if (d > e) easy = true;
        }
        FlowPrice tmp;
        auto& z = easy ? *this : tmp;
        z = a;
        z.add(w);
        // 简单路均可表，正溢出不能改善最短路，负溢出必有可达负环。
        if (!isfinite(z.h)) {
            if (!seen) throw overflow_error("cost");
            return w < 0 ? -1 : 0;
        }
        if (tight) return z == *this;
        if (easy) return 1;
        if (diff(z, eps) <= 0) return 0;
        *this = move(z);
        return 1;
    }
    void charge(FlowPrice& cost, int k) const {
        if (u64(F(k)) != u64(k)) throw overflow_error("flow");
        auto pay = [&](F x) {
            F y = k * x;
            cost.add(fmal(x, k, -y));
            cost.add(y);
        };
        // 把整批增量的误差与尾项夹在两份主项之间。
        F x = h / 2, y = x * k;
        cost.add(y);
        cost.add(fmal(x, k, -y));
        for (F z : t) pay(z);
        pay(h - x);
        if (!isfinite(cost.h)) throw overflow_error("cost");
    }
    explicit operator F() const {
        F a = h;
        for (int j = ssize(t); j--;)
            if (F e = merge(a, t[j])) {
                // 舍入中点的下一小项同号，向相邻浮点数再走一步。
                if (j && signbit(e) == signbit(t[j - 1]) && (a + 2 * e) - a == 2 * e)
                    a += 2 * e;
                break;
            }
        return a;
    }
};

signed main() {
    MinCostFlow<long double> f(2);
    f.add_edge(1, 2, 3, -1.25L);
    auto a = f.send(1, 2);
}
```

<a id="a123"></a>

### 03.42　上下界最小费用流

[`graph/bounded_cost_flow.hpp`](algo/graph/bounded_cost_flow.hpp) · 164 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在有向图中求指定净流量或循环流的最小费用，支持负费用环。
- **复杂度**　辅助网络需送 F 单位时，最坏时间 O((F+1)n(n+m))，空间 O(n+m)。
- **限制**　边为 (u,v,下界,上界,整数费用)，上下界非负。非零需求时源汇须不同。上界总和加需求绝对值须能存入 int，总费用须在 i128 内。
- **接口**　bounded_cost_flow(n,edges,s,t,demand) 返回可空的费用与从 1 开始的边流量。demand 为负时净流从 t 到 s。省略后三项求循环流。
- **思路**　正费取下界，负费取上界，补平衡时只需非负费用。已平衡直接返回。定值边和自环只计初值，其他边按原顺序恢复改变量。
- **推导**　负费用边先送满，减少一单位相当于沿反向付出原费用的相反数。把所有边的初始流量及费用计入后，剩余网络从非负费用出发，补齐不平衡量即可还原原问题。
- **测试**　[graph_cost](tests/graph_cost.cpp) · [graph_cost_extra](tests/graph_cost_extra.cpp)

```cpp
struct FlowPrice;
template <class Cost = int> struct MinCostFlow {
    static constexpr bool real = is_floating_point_v<Cost>;
    using Sum = conditional_t<real, long double, i128>;
    using Price = conditional_t<real, FlowPrice, i128>;
    struct Arc {
        int to, cap;
    };
    vector<Sum> cost{0};
    int n;
    Sum eps;
    u128 cap = 1;
    vector<vector<int>> g;
    vector<Arc> arc{{}, {}};
    explicit MinCostFlow(int n, Sum eps = 0) : n(n), eps(eps), g(n + 1) {}
    int add_edge(int u, int v, int c, Sum w) {
        int i = ssize(arc);
        g[u].push_back(i);
        g[v].push_back(i + 1);
        if constexpr (real)
            if (w) cost[0] = max(cost[0], abs(w)), cap += c;
        cost.push_back(w);
        arc.push_back({v, c});
        arc.push_back({u, 0});
        return i / 2;
    }
    int flow(int id) const { return arc[2 * id + 1].cap; }
    optional<pair<int, Sum>> send(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return pair<int, Sum>{};
        if constexpr (real) return Price::send(*this, s, t, limit);
        return solve(s, t, limit, eps, cost);
    }
    template <class C>
    optional<pair<int, C>> solve(int s, int t, int limit, C eps, const vector<C>& price) {
        constexpr bool exact = is_floating_point_v<C>;
        using Label = conditional_t<exact, FlowPrice, i128>;
        int total = 0;
        Label spent{}, last{};
        if constexpr (!exact) last = price[0];
        vector<Label> d(n + 1);
        vector<int> p(n + 1);
        queue<int> q;
        // 正反弧共用原价。逆向在距离上直接做减法，避免取反 i128 最小值。
        auto relax = [&](int u, int i, bool tight) -> int {
            auto [v, cap] = arc[i];
            if (!cap) return 0;
            C w = price[i / 2];
            if constexpr (exact)
                return d[v].relax(d[u], i & 1 ? -w : w, eps, p[v], tight);
            else {
                i128 z;
                if (i & 1 ? __builtin_sub_overflow(d[u], w, &z)
                          : __builtin_add_overflow(d[u], w, &z))
                    return d[u] < 0 ? -1 : 0;
                if (tight) return z == d[v];
                if (p[v] && (z >= d[v] || u128(d[v]) - z <= u128(eps))) return 0;
                d[v] = z;
                return 1;
            }
        };
        while (total < limit) {
            fill(p.begin(), p.end(), 0);
            d[s] = {};
            p[s] = -1;
            q.push(s);
            // p 的负号表示在队中。无可达负环时，第 n 轮不应再有改善。
            for (int r = n; !q.empty(); --r) {
                if (!r) return nullopt;
                for (int k = ssize(q); k; --k) {
                    int u = q.front();
                    q.pop();
                    p[u] = -p[u];
                    for (int i : g[u]) {
                        int v = arc[i].to, ok = relax(u, i, false);
                        if (!ok) continue;
                        if (ok < 0 || u == v) return nullopt;
                        if (p[v] >= 0) q.push(v);
                        p[v] = -i;
                    }
                }
            }
            if (!p[t]) break;
            // 先沿前驱送一条。同价时试送紧路，复用 p 的负号标记当前栈。
            vector<int> cur;
            int before = total, u = t;
            while (u) {
                if (u == t) {
                    int x = limit - total;
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        x = min(x, arc[p[v] = abs(p[v])].cap);
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        arc[p[v]].cap -= x, arc[p[v] ^ 1].cap += x;
                    if ((total += x) == limit || last != d[t]) break;
                    cur.resize(n + 1);
                    p[u = s] = -1;
                } else if (cur[u] == ssize(g[u])) {
                    // 退到源点时，标记 −1 经反弧 0 回到哨兵点。
                    u = arc[(-exchange(p[u], 0)) ^ 1].to;
                } else {
                    int i = g[u][cur[u]], v = arc[i].to;
                    if (p[v] > 0 && relax(u, i, true) > 0)
                        p[v] = -i, u = v;
                    else
                        ++cur[u];
                }
            }
            last = d[t];
            if constexpr (exact)
                last.charge(spent, total - before);
            else
                spent = u128(spent) + u128(total - before) * last;
        }
        return pair{total, C(spent)};
    }
};

inline optional<pair<i128, vector<int>>>
bounded_cost_flow(int n, const vector<array<int, 5>>& edges, int s = 0, int t = 0,
                  int demand = 0) {
    if (demand && (s == t || s < 1 || s > n || t < 1 || t > n || demand == LLONG_MIN))
        return nullopt;
    int source = n + 1, sink = n + 2, need = 0;
    vector<int> b(n + 1), ans(1);
    ans.reserve(edges.size() + 1);
    if (demand) b[s] = demand, b[t] = -demand;
    i128 cost = 0;
    for (auto [u, v, lo, hi, w] : edges) {
        if (lo < 0 || lo > hi) return nullopt;
        // 先逐边取最便宜的流量，只需用非负费用改变初值。
        int x = w < 0 ? hi : lo;
        ans.push_back(x);
        cost += i128(x) * w;
        b[u] -= x;
        b[v] += x;
    }
    if (ranges::none_of(b, [](int x) { return x != 0; })) return pair{cost, move(ans)};
    MinCostFlow<> f(sink);
    f.cost.reserve(edges.size() + n + 1);
    f.arc.reserve(2 * (edges.size() + n + 1));
    for (auto [u, v, lo, hi, w] : edges) {
        if (u == v || lo == hi) continue;
        if (w < 0)
            f.add_edge(v, u, hi - lo, -i128(w));
        else
            f.add_edge(u, v, hi - lo, w);
    }
    for (int i = 1; i <= n; ++i)
        if (b[i] > 0) {
            f.add_edge(source, i, b[i], 0);
            need += b[i];
        } else if (b[i] < 0)
            f.add_edge(i, sink, -b[i], 0);
    auto a = f.send(source, sink, need);
    if (!a || a->first < need) return nullopt;
    for (int i = 1, j = 0; i <= ssize(edges); ++i) {
        auto [u, v, lo, hi, w] = edges[i - 1];
        if (u != v && lo < hi) ans[i] += (w < 0 ? -1 : 1) * f.flow(++j);
    }
    return pair{cost + a->second, move(ans)};
}

signed main() {
    auto ans = bounded_cost_flow(2, {{1, 2, 1, 4, -2}}, 1, 2, 3);
}
```

<a id="a124"></a>

### 03.43　KM 最大权完美匹配

[`graph/assignment.hpp`](algo/graph/assignment.hpp) · 56 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求二分图最大权完美匹配。
- **复杂度**　时间 O(n³)，给定矩阵外空间 O(n)。
- **限制**　方阵从 1 开始，用 nullopt 表示缺边，允许负权。
- **接口**　maximum_assignment(w) 无解返回空，成功时 weight 是 i128 总权，right[j] 是匹配的左点。
- **思路**　列最大值作初始势。已匹配行的势用紧边反推，空列放在数组前端，同距离优先增广。到达空列后只调整本轮确定过的列。
- **推导**　先从每列权重中减去固定的列最大值。新行起点距离从 0 起，初始转移非负。已匹配行的每条交替边按匹配紧边消去行势。确定空列后，已确定各列的势加上终点距离减本列距离，正好让路径仍紧，最优值等于原列最大值之和减去历次终点距离。
- **测试**　[graph_assignment_extra](tests/graph_assignment_extra.cpp) · [graph_matching](tests/graph_matching.cpp)
- **整题**　[graph_assignment](examples/graph_assignment.cpp)

```cpp
struct Assignment {
    i128 weight;
    vector<int> right;
};
inline optional<Assignment> maximum_assignment(const vector<vector<optional<int>>>& w) {
    int n = max<int>(0, ssize(w) - 1);
    constexpr i128 inf = i128(1) << 120;
    vector<int> m(n + 1), p(n + 1), id(n + 1);
    vector<i128> b(n + 1, LLONG_MIN), d(n + 1);

    iota(id.begin(), id.end(), 0LL);
    // 列最大值是初始可行势。列势只增，未插入行的所有约化费用均非负。
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (w[i][j]) b[j] = max(b[j], i128(*w[i][j]));
    i128 ans = accumulate(b.begin() + 1, b.end(), i128(0));
    for (int i = 1; i <= n; ++i) {
        m[0] = i;
        int y = 0, k = n, h = n + 1 - i;
        i128 z;
        // id 前 h 个是空列，末尾是已定列。相同距离优先通往空列。
        while (true) {
            int x = m[y], at = 0;
            // 非虚列的匹配边紧，用列势和匹配权反推行势。
            i128 a = y ? d[y] + *w[x][y] - b[y] : 0;
            z = inf;
            for (int t = 1; t <= k; ++t) {
                int j = id[t];
                i128 r = w[x][j] ? a + b[j] - *w[x][j] : inf;
                if (!y || r < d[j]) d[j] = r, p[j] = y;
                if (d[j] < z) {
                    z = d[j];
                    at = t;
                    // 只有空列能直接结束增广，否则同距列仍须全部松弛。
                    if (t <= h && z == d[y]) break;
                }
            }
            if (!at) return nullopt;
            y = id[at];
            swap(id[at], id[at <= h ? h : k--]);
            if (!m[y]) break;
        }
        ans -= z;
        for (int t = k + 1; t <= n; ++t) {
            int j = id[t];
            b[j] += z - d[j];
        }
        while (y) m[y] = m[p[y]], y = p[y];
    }
    m[0] = 0;
    return Assignment{ans, move(m)};
}

signed main() {
    auto a = maximum_assignment({{}, {0, -2, 5}, {0, 1, nullopt}});
}
```

<a id="a125"></a>

### 03.44　两表各半的最大权匹配

[`graph/balanced_assignment.hpp`](algo/graph/balanced_assignment.hpp) · 118 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　每行在两张权值表中选一张，恰好各用一半，求最大权完美匹配。
- **复杂度**　最坏 O(C(n,n/2)·n²)，含递归栈空间 O(n²)。
- **限制**　一基完全方阵，负权可用，n 为偶数。指数搜索，只用于小规模，混合实测至 18 阶，特定结构另测至 42 阶。
- **接口**　balanced_assignment(a,b) 返回 i128 最优总权。
- **思路**　逐格放宽后解一次 KM，同排列取前 k 个差值。按第一个必须改表的行分支，只重增广一次。根用独立列和换列环的同余条件加强上界。
- **推导**　给所有 B 格加同一补贴，原答案只平移 n/2 倍补贴。新排列相对旧排列是一组换列环。每个环损失非负，B 的数量变化总和等于配额差。同余只给必要条件，不能代替分支。
- **测试**　[graph_assignment_extra](tests/graph_assignment_extra.cpp) · [graph_matching](tests/graph_matching.cpp)
- **整题**　[graph_balanced](examples/graph_balanced.cpp)

```cpp
inline i128 balanced_assignment(const vector<vector<int>>& a,
                                const vector<vector<int>>& b) {
    int n = max<int>(0, ssize(a) - 1);
    assert(n % 2 == 0);
    const i128 inf = i128(1) << 120;
    vector<int> type(n + 1, -1), prev(n + 1), id(n + 1);
    vector<i128> d(n + 1);
    iota(id.begin(), id.end(), 0LL);
    for (int i = 1; i <= n; ++i)
        d[i] = (i128)*ranges::max_element(a[i] | views::drop(1)) -
               *ranges::max_element(b[i] | views::drop(1));
    ranges::sort(d | views::drop(1));
    i128 t = n ? (d[n / 2] + d[n / 2 + 1]) / 2 : 0, best = -inf, cap = inf;
    auto w = [&](int x, int j) {
        i128 u = a[x][j], v = b[x][j] + t;
        return type[x] < 0 ? max(u, v) : type[x] ? v : u;
    };
    // m 是列匹配，p 是列势。col 非零时只释放改色行，再增广一次。
    auto dfs = [&](auto&& self, int col, int k, auto m, auto p) -> void {
        for (int i = col ? exchange(m[col], 0LL) : 1; i <= n; ++i) {
            m[0] = i;
            int u = 0, h = n;
            i128 z;
            do {
                int x = m[u], at = 0;
                i128 base = u ? d[u] + w(x, u) - p[u] : 0;
                z = inf;
                for (int j = 1; j <= h; ++j) {
                    int v = id[j];
                    i128 r = base + p[v] - w(x, v);
                    if (!u || r < d[v]) d[v] = r, prev[v] = u;
                    if (d[v] < z || (d[v] == z && !m[v])) z = d[v], at = j;
                }
                u = id[at];
                swap(id[at], id[h--]);
            } while (m[u]);
            for (int j = h + 2; j <= n; ++j) p[id[j]] += z - d[id[j]];
            while (u) m[u] = m[prev[u]], u = prev[u];
            if (col) break;
        }
        i128 hi = 0;
        vector<pair<i128, int>> gap;
        gap.reserve(n);
        for (int j = 1; j <= n; ++j) {
            int x = m[j];
            hi += w(x, j);
            if (type[x] < 0) gap.emplace_back(b[x][j] + t - a[x][j], j);
        }
        if (hi <= best) return;
        // 在当前排列中选增益最大的 k 行用 B，得到一个可行解。
        ranges::sort(gap, greater<>());
        int h = gap.size(), need = k;
        i128 lo = hi;
        for (int i = 0; i < h; ++i) {
            i128 z = gap[i].first;
            need -= z > 0;
            if ((i < k) != (z > 0)) lo -= abs(z);
        }
        best = max(best, lo);
        if (hi <= best || best >= cap) return;
        if (!col) {
            vector z(n + 1, vector<pair<i128, int>>(n + 1));
            auto color = [&](int x, int j) { return b[x][j] + t > a[x][j]; };
            // 给选 B 的损失加同一价格，允许各列独立选行。
            cap = hi + k * gap[k].first;
            ranges::fill(d, inf);
            for (int u = 1; u <= n; ++u) {
                int x = m[u];
                for (int v = 1; v <= n; ++v) {
                    i128 l = w(x, u) - a[x][v], r = w(x, u) - b[x][v] - t;
                    d[v] = min(d[v], min(l, r + gap[k].first) + p[v] - p[u]);
                    z[u][v] = {min(l, r), (l > r) - color(x, u)};
                }
            }
            for (int i = 1; i <= n; ++i) cap -= d[i];
            if (cap <= best) return;
            // 由 i 到 h 再到 j，接原弧 j 到 i 闭环，按 B 的数量变化记最低损失。
            vector<i128> loss(2 * n, inf);
            for (int h = 1; h <= n; ++h)
                for (int i = 1; i <= n; ++i)
                    for (int j = 1; j <= n; ++j) {
                        auto [a1, c] = z[i][h];
                        auto [b1, e] = z[h][j];
                        i128 sum = a1 + b1;
                        if (sum < z[i][j].first) z[i][j] = {sum, c + e};
                        if (i > h || j > h) continue;
                        int x = m[j], y = c + e - color(x, j);
                        i128 u = sum + w(x, j);
                        loss[abs(y)] = min(loss[abs(y)], u - a[x][i]);
                        loss[abs(y + 1)] = min(loss[abs(y + 1)], u - b[x][i] - t);
                    }
            // 若模数不整除配额差，至少有一个环的变化也不能被它整除。
            for (int m = 2; m <= 2 * n; ++m)
                if (need % m) {
                    i128 step = inf;
                    for (int j = 1; j < 2 * n; ++j)
                        if (j % m) step = min(step, loss[j]);
                    cap = min(cap, hi - step);
                }
        }
        // 前 k+1 项里必有一行改 A，或从第 k 项往后必有一行改 B。
        int c = k < h && gap[k].first > 0;
        for (int i = k - !c; i >= 0 && i < h && best < min(cap, hi); i += c ? -1 : 1) {
            int j = gap[i].second;
            type[m[j]] = !c;
            self(self, j, c ? i : k - 1, m, p);
            type[m[j]] = c;
        }
        for (auto [v, j] : gap) type[m[j]] = -1;
    };
    dfs(dfs, 0, n / 2, vector<int>(n + 1), vector<i128>(n + 1));
    return best - t * (n / 2);
}

signed main() {
    vector<vector<int>> a{{}, {0, 2, 1}, {0, 3, 4}};
    auto value = balanced_assignment(a, a);
}
```

<a id="a126"></a>

### 03.45　点收益与有向割罚分

[`graph/profit_cut.hpp`](algo/graph/profit_cut.hpp) · 98 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在所有点集 S 中最大化点权和减去从 S 指向外部的边权和，允许空集。
- **复杂度**　令 L=min(n,m+1)，一次求割最坏 O(n+mL²)，空间 O(n+m)。
- **限制**　点数、正反弧合计加二均在 int32_t 内。点权绝对值和加罚分总和在 i128 内。每条罚边容量是非负 int。
- **接口**　ProfitCut f(n,m)，填写 f.x[1..n] 后用 add(u,v,c) 加边。cut() 返回所有最优集的交集标记，改写余额和残量，最优值是剩余正余额之和。
- **思路**　沿残量弧转账保持每个集合的净值。从正点分层，逆层填补亏损。反复重算时换向一次，结束后恢复原方向再找交集。
- **推导**　若沿 u 到 v 的弧送 z，x[u] 减 z，x[v] 加 z，正向容量减 z，反向加 z。只选一个端点时两项恰好抵消。没有负点从正点可达时，取这个可达集必得全部正余额且不付罚分。达到上界的点集必须含所有正点并对正容量弧封闭。
- **测试**　[graph_closure_extra](tests/graph_closure_extra.cpp)

```cpp
struct ProfitCut {
    struct Arc {
        int32_t to, next;
        int c;
    };
    int n;
    vector<i128> x;
    vector<int32_t> head;
    vector<Arc> e{{}, {}};
    ProfitCut(int n, int m) : n(n) {
        if (u64(n) > INT32_MAX || u64(m) > (INT32_MAX - 2) / 2)
            throw length_error("ProfitCut");
        x.resize(n + 1);
        head.resize(n + 1);
        e.reserve(2 * m + 2);
    }
    // x(S) 减去出割容量不变。先在新边上就地抵消一部分盈亏。
    void add(int u, int v, int c) {
        if (u == v || !c) return;
        if (ssize(e) >= INT32_MAX) throw length_error("ProfitCut");
        int z = clamp<i128>(min(x[u], -x[v]), 0, c);
        x[u] -= z;
        x[v] += z;
        e.push_back({(int32_t)v, exchange(head[u], e.size()), c - z});
        e.push_back({(int32_t)u, exchange(head[v], e.size()), z});
    }
    vector<char> cut() {
        int limit = min<int>(n, ssize(e) / 2);
        vector<int32_t> q, d(n + 1);
        int rounds = 0;
        bool back = false;
        while (true) {
            q.clear();
            for (int u = 1; u <= n; ++u)
                if (x[u] > 0)
                    q.push_back(u), d[u] = 0;
                else
                    d[u] = limit;
            queue<int32_t> a;
            int cnt = q.size();
            for (int j = 0; j < ssize(q); ++j) {
                int u = q[j];
                if (x[u] < 0) a.push(u);
                for (int i = head[u]; i; i = e[i].next) {
                    int v = e[i].to;
                    if (e[i].c && d[v] == limit) d[v] = d[u] + 1, q.push_back(v);
                }
            }
            bool done = a.empty();
            if (done && !back) {
                vector<char> side(n + 1);
                for (int u : q) side[u] = 1;
                return side;
            }
            // 从亏损点逆着紧弧取回收益，调高 n 次后重算精确距离。
            auto cur = head;
            int left = n;
            while (!a.empty() && left) {
                int v = a.front();
                a.pop();
                auto& i = cur[v];
                while (x[v] < 0 && i) {
                    int u = e[i].to;
                    int& c = e[i ^ 1].c;
                    if (c && d[v] > d[u]) {
                        int z = min<i128>(-x[v], c);
                        c -= z;
                        e[i].c += z;
                        if (x[u] > 0 && x[u] <= z) --cnt;
                        if (x[u] >= 0 && x[u] < z) a.push(u);
                        x[v] += z;
                        x[u] -= z;
                        if (!cnt && !back) return vector<char>(n + 1);
                    } else
                        i = e[i].next;
                }
                if (x[v] < 0) {
                    --left;
                    ++d[v];
                    if (d[v] < limit) i = head[v], a.push(v);
                }
            }
            // 连续四轮用尽调高预算就换向。反向完成后还原，再求最小最优集。
            if (done || (!left && !back && ++rounds == 4)) {
                for (int i = 2; i < ssize(e); i += 2) swap(e[i].c, e[i ^ 1].c);
                for (int u = 1; u <= n; u++) x[u] = -x[u];
                back = !back;
            }
        }
    }
};

signed main() {
    ProfitCut f(2, 1);
    f.x[1] = 5; f.x[2] = -3;
    f.add(1, 2, 2);
    auto side = f.cut();
}
```

<a id="a127"></a>

### 03.46　最大权闭合子图

[`graph/closure.hpp`](algo/graph/closure.hpp) · 108 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在选择依赖下最大化点权和。
- **复杂度**　L=min(n,m+1)，最坏时间 O(n+mL²)，空间 O(n+m)。
- **限制**　点权从 1 开始，正权和不超过 LLONG_MAX。依赖 (u,v) 表示选 u 必选 v。点数和 2m+2 均在 int32_t 内。
- **接口**　maximum_closure(w,edges) 返回最优权和与全部最优闭集的交集，允许空集。
- **思路**　把每条依赖变为有向割罚分，取所有最优点集的交。
- **推导**　正权和 P 不超过 LLONG_MAX。每条依赖罚 LLONG_MAX，违反依赖至多得零。正最优时所有最优集合法。最优为零时空集也最优，取全部最优集的交恰得空集。
- **测试**　[graph_closure_extra](tests/graph_closure_extra.cpp) · [graph_flow](tests/graph_flow.cpp)

```cpp
struct ProfitCut {
    struct Arc {
        int32_t to, next;
        int c;
    };
    int n;
    vector<i128> x;
    vector<int32_t> head;
    vector<Arc> e{{}, {}};
    ProfitCut(int n, int m) : n(n) {
        if (u64(n) > INT32_MAX || u64(m) > (INT32_MAX - 2) / 2)
            throw length_error("ProfitCut");
        x.resize(n + 1);
        head.resize(n + 1);
        e.reserve(2 * m + 2);
    }
    // x(S) 减去出割容量不变。先在新边上就地抵消一部分盈亏。
    void add(int u, int v, int c) {
        if (u == v || !c) return;
        if (ssize(e) >= INT32_MAX) throw length_error("ProfitCut");
        int z = clamp<i128>(min(x[u], -x[v]), 0, c);
        x[u] -= z;
        x[v] += z;
        e.push_back({(int32_t)v, exchange(head[u], e.size()), c - z});
        e.push_back({(int32_t)u, exchange(head[v], e.size()), z});
    }
    vector<char> cut() {
        int limit = min<int>(n, ssize(e) / 2);
        vector<int32_t> q, d(n + 1);
        int rounds = 0;
        bool back = false;
        while (true) {
            q.clear();
            for (int u = 1; u <= n; ++u)
                if (x[u] > 0)
                    q.push_back(u), d[u] = 0;
                else
                    d[u] = limit;
            queue<int32_t> a;
            int cnt = q.size();
            for (int j = 0; j < ssize(q); ++j) {
                int u = q[j];
                if (x[u] < 0) a.push(u);
                for (int i = head[u]; i; i = e[i].next) {
                    int v = e[i].to;
                    if (e[i].c && d[v] == limit) d[v] = d[u] + 1, q.push_back(v);
                }
            }
            bool done = a.empty();
            if (done && !back) {
                vector<char> side(n + 1);
                for (int u : q) side[u] = 1;
                return side;
            }
            // 从亏损点逆着紧弧取回收益，调高 n 次后重算精确距离。
            auto cur = head;
            int left = n;
            while (!a.empty() && left) {
                int v = a.front();
                a.pop();
                auto& i = cur[v];
                while (x[v] < 0 && i) {
                    int u = e[i].to;
                    int& c = e[i ^ 1].c;
                    if (c && d[v] > d[u]) {
                        int z = min<i128>(-x[v], c);
                        c -= z;
                        e[i].c += z;
                        if (x[u] > 0 && x[u] <= z) --cnt;
                        if (x[u] >= 0 && x[u] < z) a.push(u);
                        x[v] += z;
                        x[u] -= z;
                        if (!cnt && !back) return vector<char>(n + 1);
                    } else
                        i = e[i].next;
                }
                if (x[v] < 0) {
                    --left;
                    ++d[v];
                    if (d[v] < limit) i = head[v], a.push(v);
                }
            }
            // 连续四轮用尽调高预算就换向。反向完成后还原，再求最小最优集。
            if (done || (!left && !back && ++rounds == 4)) {
                for (int i = 2; i < ssize(e); i += 2) swap(e[i].c, e[i ^ 1].c);
                for (int u = 1; u <= n; u++) x[u] = -x[u];
                back = !back;
            }
        }
    }
};

inline pair<int, vector<int>> maximum_closure(const vector<int>& w,
                                              const vector<array<int, 2>>& edges) {
    int n = max<int>(0, ssize(w) - 1), value = 0;
    ProfitCut f(n, edges.size());
    for (int u = 1; u <= n; ++u) f.x[u] = w[u];
    for (auto [u, v] : edges) f.add(u, v, LLONG_MAX);
    auto side = f.cut();
    vector<int> a;
    for (int u = 1; u <= n; ++u)
        if (side[u]) a.push_back(u), value += w[u];
    return {value, move(a)};
}

signed main() {
    auto ans = maximum_closure({0, 7, -3}, {{1, 2}});
}
```

<a id="a128"></a>

### 03.47　最大密度子图

[`graph/densest_subgraph.hpp`](algo/graph/densest_subgraph.hpp) · 146 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在非空点集中最大化诱导边数与点数之比。
- **复杂度**　至多 R=O(min(n,1+log(1+mn²))) 次割。L=min(n,m+1)，时间 O((R+1)(n+mL²))，空间 O(n+m)。
- **限制**　无向多重图，每个自环计一边。点数和 2m+2 均在 int32_t 内。n=0 返回空集。
- **接口**　densest_subgraph(n,edges) 返回一组最优点。
- **思路**　先剥叶，森林直接取最大树。密度 p/q 时，把每条边定向，给起点 q 的收益并设 q 的出割罚分。最大化 qE−pV，增益为正便缩到最优点集。
- **推导**　密度参数增大时，最优点集只会缩小。诱导边数对集合超模，将前后两轮最优解换成并与交，总目标至少多出密度差乘以后者新增的点数。最优性迫使新增点数为零。
- **测试**　[graph_closure_extra](tests/graph_closure_extra.cpp) · [graph_flow](tests/graph_flow.cpp)

```cpp
struct ProfitCut {
    struct Arc {
        int32_t to, next;
        int c;
    };
    int n;
    vector<i128> x;
    vector<int32_t> head;
    vector<Arc> e{{}, {}};
    ProfitCut(int n, int m) : n(n) {
        if (u64(n) > INT32_MAX || u64(m) > (INT32_MAX - 2) / 2)
            throw length_error("ProfitCut");
        x.resize(n + 1);
        head.resize(n + 1);
        e.reserve(2 * m + 2);
    }
    // x(S) 减去出割容量不变。先在新边上就地抵消一部分盈亏。
    void add(int u, int v, int c) {
        if (u == v || !c) return;
        if (ssize(e) >= INT32_MAX) throw length_error("ProfitCut");
        int z = clamp<i128>(min(x[u], -x[v]), 0, c);
        x[u] -= z;
        x[v] += z;
        e.push_back({(int32_t)v, exchange(head[u], e.size()), c - z});
        e.push_back({(int32_t)u, exchange(head[v], e.size()), z});
    }
    vector<char> cut() {
        int limit = min<int>(n, ssize(e) / 2);
        vector<int32_t> q, d(n + 1);
        int rounds = 0;
        bool back = false;
        while (true) {
            q.clear();
            for (int u = 1; u <= n; ++u)
                if (x[u] > 0)
                    q.push_back(u), d[u] = 0;
                else
                    d[u] = limit;
            queue<int32_t> a;
            int cnt = q.size();
            for (int j = 0; j < ssize(q); ++j) {
                int u = q[j];
                if (x[u] < 0) a.push(u);
                for (int i = head[u]; i; i = e[i].next) {
                    int v = e[i].to;
                    if (e[i].c && d[v] == limit) d[v] = d[u] + 1, q.push_back(v);
                }
            }
            bool done = a.empty();
            if (done && !back) {
                vector<char> side(n + 1);
                for (int u : q) side[u] = 1;
                return side;
            }
            // 从亏损点逆着紧弧取回收益，调高 n 次后重算精确距离。
            auto cur = head;
            int left = n;
            while (!a.empty() && left) {
                int v = a.front();
                a.pop();
                auto& i = cur[v];
                while (x[v] < 0 && i) {
                    int u = e[i].to;
                    int& c = e[i ^ 1].c;
                    if (c && d[v] > d[u]) {
                        int z = min<i128>(-x[v], c);
                        c -= z;
                        e[i].c += z;
                        if (x[u] > 0 && x[u] <= z) --cnt;
                        if (x[u] >= 0 && x[u] < z) a.push(u);
                        x[v] += z;
                        x[u] -= z;
                        if (!cnt && !back) return vector<char>(n + 1);
                    } else
                        i = e[i].next;
                }
                if (x[v] < 0) {
                    --left;
                    ++d[v];
                    if (d[v] < limit) i = head[v], a.push(v);
                }
            }
            // 连续四轮用尽调高预算就换向。反向完成后还原，再求最小最优集。
            if (done || (!left && !back && ++rounds == 4)) {
                for (int i = 2; i < ssize(e); i += 2) swap(e[i].c, e[i ^ 1].c);
                for (int u = 1; u <= n; u++) x[u] = -x[u];
                back = !back;
            }
        }
    }
};

inline vector<int> densest_subgraph(int n, vector<array<int, 2>> edges) {
    vector<int> best(n);
    iota(best.begin(), best.end(), 1LL);
    // 有环时反复去掉叶与孤点不降低最大密度。森林直接取最大树。
    {
        vector<int> d(n + 1), x(n + 1), q;
        for (auto [u, v] : edges) {
            ++d[u];
            ++d[v];
            x[u] ^= v;
            x[v] ^= u;
        }
        for (int u : best)
            if (d[u] < 2) q.push_back(u);
        for (int i = 0; i < ssize(q); ++i) {
            int u = q[i], v = x[u];
            if (!v) continue;
            x[v] ^= u;
            if (--d[v] == 1) q.push_back(v);
        }
        if (ssize(q) == n) {
            int r = 0;
            for (int u : views::reverse(q)) {
                x[u] = x[u] ? x[x[u]] : u;
                ++d[x[u]];
                if (d[x[u]] > d[r]) r = x[u];
            }
            erase_if(best, [&](int u) { return x[u] != r; });
            return best;
        }
        erase_if(best, [&](int u) { return d[u] < 2; });
        erase_if(edges, [&](auto e) { return d[e[0]] < 2 || d[e[1]] < 2; });
        if (best.size() == edges.size()) return best;
    }
    while (true) {
        ProfitCut f(n, edges.size());
        int q = best.size(), p = edges.size();
        for (int u : best) f.x[u] = -p;
        // 给一端 q 的收益。若另一端未选，出割罚边会将收益扣回。
        for (auto [u, v] : edges) {
            if (f.x[u] > f.x[v]) swap(u, v);
            f.x[u] += q;
            f.add(u, v, q);
        }
        auto side = f.cut();
        if (ranges::none_of(side, identity{})) return best;
        erase_if(best, [&](int u) { return !side[u]; });
        erase_if(edges, [&](auto e) { return !side[e[0]] || !side[e[1]]; });
    }
}

signed main() {
    auto nodes = densest_subgraph(3, {{1, 2}, {2, 3}});
}
```

<a id="a129"></a>

### 03.48　DAG 最小路径覆盖

[`graph/dag_cover.hpp`](algo/graph/dag_cover.hpp) · 66 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　用最少的点不交路径覆盖全部顶点。
- **复杂度**　时间 O(n+m√(k+1))，k 为匹配数。空间 O(n+m)。
- **限制**　仅适用于 DAG，含孤点。用原边，不取传递闭包。
- **接口**　path_cover(n,edges) 返回路径列表，每条路径为顶点序列。
- **思路**　每个顶点至多有一个前驱和一个后继。原边拆点匹配后从无前驱的点沿匹配边还原。
- **推导**　匹配中的一条边指定前驱和后继，各点的入度与出度至多为一。无环性保证这些边组成若干条路径，每用一条边就少一条路径。若允许链中相邻点仅需可达，先取传递闭包。
- **测试**　[graph_coloring_match](tests/graph_coloring_match.cpp) · [graph_matching](tests/graph_matching.cpp)

```cpp
struct BipartiteMatching {
    int size = 0;
    vector<int> left, right;
    BipartiteMatching(int n, int m, const vector<array<int, 2>>& edges)
        : left(n + 1), right(m + 1) {
        vector<int> b(n + 2), rows;
        for (auto [u, v] : edges) {
            if (!b[u]++) rows.push_back(u);
            if (!left[u] && !right[v]) left[u] = v, right[v] = u, ++size;
        }
        int bound = min<int>(m, rows.size());
        if (size == bound) return;
        partial_sum(b.begin(), b.end(), b.begin());
        vector<int> a(edges.size()), q, d(n + 1);
        for (auto [u, v] : edges) a[--b[u]] = v;
        while (size < bound) {
            q.clear();
            d[0] = 0;
            for (int u : rows)
                if ((d[u] = left[u] ? 0 : -1)) q.push_back(u);
            for (int j = 0; j < ssize(q) && !d[0]; ++j) {
                int u = q[j];
                for (int i = b[u]; i < b[u + 1]; ++i)
                    if (int w = right[a[i]]; !d[w]) d[w] = d[u] - 1, q.push_back(w);
            }
            if (!d[0]) break;
            // 负层号首次入栈时改作非负游标。0 号左点代表任意空闲右点。
            for (int s : rows)
                if (!left[s]) {
                    q.assign(1, s);
                    while (!q.empty()) {
                        int u = q.back(), &i = d[u];
                        if (i < 0) i = b[u];
                        if (i == b[u + 1])
                            q.pop_back();
                        else if (int v = a[i++]; d[right[v]] == -ssize(q) - 1) {
                            if (right[v])
                                q.push_back(right[v]);
                            else {
                                ++size;
                                for (int x : q | views::reverse)
                                    right[v] = x, swap(left[x], v);
                                q.clear();
                            }
                        }
                    }
                }
        }
    }
};

inline vector<vector<int>> path_cover(int n, const vector<array<int, 2>>& edges) {
    BipartiteMatching f(n, n, edges);
    vector<vector<int>> paths;
    paths.reserve(n - f.size);
    for (int i = 1; i <= n; ++i)
        if (!f.right[i]) {
            auto& path = paths.emplace_back();
            for (int u = i; u; u = f.left[u]) path.push_back(u);
        }
    return paths;
}

signed main() {
    auto paths = path_cover(3, {{1, 2}, {1, 3}});
}
```

<a id="a130"></a>

### 03.49　DAG 最大反链与可选点

[`graph/antichain.hpp`](algo/graph/antichain.hpp) · 99 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　构造最大反链并标记能出现在某个最优解中的点。
- **复杂度**　最坏时间 O(n+nm)，空间 O(n+m)，重边计入 m。
- **限制**　输入为有向无环图，反链中任意两点互不可达。
- **接口**　Antichain(n,edges) 提供宽度 width、一组方案 chosen 和所有最优方案并集 possible。
- **思路**　逐个加入左点。沿原图延长传递段或换掉匹配行，失败时保留已封闭的右点。缩掉匹配对，强连通分量判断左右副本能否分居割的两侧。
- **推导**　右点到同号左点的中继弧允许延长一条传递边。若一次增广失败，已到达右点全已匹配且不会离开。把匹配左右点缩为左点，未匹配右点缩到汇。某点可选当且仅当右点不在固定源侧，且左点无法到达右点。
- **测试**　[graph_closure_extra](tests/graph_closure_extra.cpp) · [graph_matching](tests/graph_matching.cpp)
- **整题**　[graph_antichain](examples/graph_antichain.cpp)

```cpp
// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

struct Antichain {
    int width = 0;
    vector<char> chosen, possible;
    Antichain(int n, const vector<array<int, 2>>& edges)
        : chosen(n + 1), possible(n + 1) {
        int t = n + 1;
        vector<vector<int>> g(t + 1);
        for (auto [u, v] : edges) g[u].push_back(v);
        vector<int> m(n + 1), p(n + 1, -1), q;
        for (int i = 1; i <= n; ++i) {
            m[0] = i;
            q.assign(1, 0);
            int y = 0;
            for (int k = 0; k < ssize(q) && !y; ++k) {
                int u = q[k];
                // 换掉原匹配行，或沿原图延长同一条可达边。
                for (int a : {m[u], u})
                    for (int v : g[a])
                        if (p[v] < 0) {
                            p[v] = a == u ? p[u] : u;
                            q.push_back(v);
                            if (!m[v]) {
                                y = v;
                                break;
                            }
                        }
            }
            // 失败时到达的右点构成闭集，之后任何增广路都不经过它们。
            if (!y) {
                ++width;
                chosen[i] = 1;
                continue;
            }
            while (y) m[y] = m[p[y]], y = p[y];
            for (int v : q) p[v] = -1;
        }

        // 失败的根和右点的匹配行就是源侧。未匹配右点归汇，补从汇出发的虚弧。
        for (int i = 1; i <= n; ++i) possible[i] = p[i] < 0, p[i] = 0;
        for (int i = 1; i <= n; ++i)
            if (m[i]) {
                p[m[i]] = i;
                chosen[m[i]] = !possible[i];
            } else
                m[i] = t;
        int h = n;
        auto id = scc_ids(t, [&](int u) {
                      if (u == t) return h ? h-- : 0LL;
                      if (g[u].empty()) return exchange(p[u], 0);
                      int v = g[u].back();
                      g[u].pop_back();
                      return m[v];
                  }).second;
        for (int i = 1; i <= n; ++i) {
            possible[i] &= id[i] != id[m[i]];
            chosen[i] &= possible[i];
        }
    }
};

signed main() {
    Antichain a(3, {{1, 2}, {1, 3}});
}
```

<a id="a131"></a>

### 03.50　动态删边与退流

[`graph/flow_rollback.hpp`](algo/graph/flow_rollback.hpp) · 141 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在已求出的最大流上删除一条边，保持剩余网络仍为最大流。
- **复杂度**　每次局部试探 O(m+1) 时间与 O(1) 空间。含回退最坏 O(n+n²m) 时间、O(n+m) 空间。
- **限制**　输入针对原源汇 s≠t 已求满，可含环流。删除不可撤销，边号不变。
- **接口**　remove_flow_edge(f,s,t,id) 返回最大流减少量，修改 f。
- **思路**　先避开源汇改道，再看能否只补上一端。余量沿原正流退还。沿途借弧的终点和容量记录回退信息。扫描达到预算，恢复现场后交给 Dinic。
- **推导**　删去未饱和边也会损失流量。内点间改道后若缺 d，再补边尾到汇、源到边头各至多 d，至多一侧能补。两侧若各缺 a、b，应分别退 a、b，损失 min(a,b)。损失为正时由源和边尾可达的点给出割证书。
- **测试**　[graph_flow](tests/graph_flow.cpp) · [graph_flow_extra](tests/graph_flow_extra.cpp)

```cpp
struct Dinic {
    struct Arc {
        int32_t to, next;
        int cap;
    };
    struct Edge {
        int from, to, capacity, flow;
    };
    int n;
    vector<int32_t> head;
    vector<Arc> arc{{}, {}};
    explicit Dinic(int n) : n(n) {
        if (n > INT32_MAX) throw length_error("Dinic");
        head.resize(n + 1);
    }
    int edge_count() const { return ssize(arc) / 2 - 1; }
    int add_edge(int u, int v, int cap) {
        if (ssize(arc) >= INT32_MAX) throw length_error("Dinic");
        arc.push_back({(int32_t)v, exchange(head[u], ssize(arc)), cap});
        arc.push_back({(int32_t)u, exchange(head[v], ssize(arc)), 0});
        return edge_count();
    }
    Edge edge(int id) const {
        auto a = arc[2 * id], b = arc[2 * id + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }
    // 只清残量，删带流边须另行恢复守恒。
    void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

    template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const {
        vector<T> d(n + 1);
        vector<int32_t> q{(int32_t)s};
        d[s] = 1;
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = head[u]; i; i = arc[i].next) {
                int v = arc[i].to;
                if (d[v] || !arc[i ^ backward].cap) continue;
                d[v] = stop ? d[u] + 1 : 1;
                if (v == stop) return d;
                q.push_back(v);
            }
        }
        return d;
    }
    vector<char> min_cut(int s, bool backward = false) const {
        return bfs<char>(s, backward);
    }

    // 层次 DAG 上前送预流。出弧用尽即冻结，沿本轮入弧退还余量。
    int max_flow(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return 0;
        vector<int> x(n + 1);
        x[s] = limit;
        while (x[s]) {
            auto d = bfs(t, true, s);
            if (!d[s]) break;
            auto cur = head;
            vector<int> sent(edge_count() + 1);
            deque<int32_t> q{(int32_t)s};
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                while (x[u] && cur[u]) {
                    bool back = cur[u] < 0;
                    int i = abs(cur[u]), v = arc[i].to;
                    int f = back ? (d[v] == d[u] + 1 ? sent[i / 2] : 0)
                                 : (d[v] == d[u] - 1 && cur[v] > 0 ? arc[i].cap : 0);
                    if (f) {
                        f = min(f, x[u]);
                        if (!x[v] && v != t) q.push_back(v);
                        x[u] -= f;
                        x[v] += f;
                        arc[i].cap -= f;
                        arc[i ^ 1].cap += f;
                        sent[i / 2] += back ? -f : f;
                        if (!x[u]) break;
                    }
                    cur[u] = back ? -arc[i].next : arc[i].next;
                    if (!cur[u] && u != s) cur[u] = -head[u];
                }
            }
        }
        return x[t];
    }
};

inline int remove_flow_edge(Dinic& f, int s, int t, int id) {
    auto [u, v, c, x] = f.edge(id);
    f.disable(id);
    if (u == s && v == t) return x;
    // 返回还欠的量。rev 沿反向残量搜索，实际从 b 送到 a。
    auto send = [&](int a, int b, int d, bool rev = false) {
        if (a == b || !d) return 0LL;
        bool refund = b == (rev ? t : s);
        int work = f.arc.size(), p = a, i = f.head[p], j = 0;
        f.head[p] = -i;
        for (;;) {
            if (i && d && work) {
                --work;
                int q = f.arc[i].to;
                auto& r = f.arc[i ^ rev].cap;
                if (r && f.head[q] > 0 &&
                    (refund ? (i ^ rev) & 1 : (q == b || (q != s && q != t)))) {
                    int z = min(d, r);
                    f.arc[i ^ !rev].cap += z;
                    // 预支 z，原容量减请求量的正负部分分别记下两侧余量。
                    r -= d;
                    f.arc[i].to = j; // 占用点的表头为负，借终点串起入弧。
                    j = i, i = f.head[p = q];
                    f.head[p] = -i;
                    d = p == b ? 0 : z;
                    continue;
                }
            } else {
                f.head[p] = -f.head[p];
                if (!j) break;
                j = exchange(f.arc[i = j].to, p);
                p = f.arc[i ^ 1].to;
                auto& r = f.arc[i ^ rev].cap;
                f.arc[i ^ !rev].cap -= d;
                tie(r, d) = pair{d + max(r, 0LL), d - min(r, 0LL)};
            }
            i = f.arc[i].next;
        }
        return work ? d : d - f.max_flow(rev ? b : a, rev ? a : b, d);
    };
    // 禁止从源汇中转，再各补一边。两边至多一边能补到。
    int d = v == t ? send(v, u, x, true) : send(u, v, x), a = d, b = d;
    if (u != s && v != t) a = send(u, t, d), b = send(v, s, d, true);
    send(u, s, a);
    send(v, t, b, true);
    return min(a, b);
}

signed main() {
    Dinic f(2);
    int id = f.add_edge(1, 2, 5);
    f.max_flow(1, 2);
    int lost = remove_flow_edge(f, 1, 2, id);
}
```

<a id="string"></a>

## 字符串

<a id="a132"></a>

### 04.01　双模字符串哈希

[`string/string_hash.hpp`](algo/string/string_hash.hpp) · 26 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　子串快速判等与拼接。
- **复杂度**　预处理时间和空间 O(n)，取值或拼接 O(1)。
- **限制**　按字节编码，固定双模仍可能碰撞。拼接时右串长度不超过预处理长度。
- **接口**　StringHash(s)，get(l,r) 取半开区间哈希，combine(a,b,len_b) 拼接。
- **思路**　表内余数均小于 2³²，乘法提升到 64 位。以模数减前缀哈希作左段，复用拼接公式取子串。
- **测试**　[string_matching](tests/string_matching.cpp)

```cpp
struct StringHash {
    using Hash = array<int, 2>;
    using Row = array<uint32_t, 2>;
    static constexpr Hash mod{1000000007, 1000000009}, base{1109, 3307};
    vector<Row> h, power;
    explicit StringHash(string_view s) : h(s.size() + 1), power(h.size()) {
        power[0] = {1, 1};
        for (int i = 0; i < ssize(s); ++i)
            for (int j : {0, 1}) {
                h[i + 1][j] = (h[i][j] * base[j] + (unsigned char)s[i] + 1) % mod[j];
                power[i + 1][j] = power[i][j] * base[j] % mod[j];
            }
    }
    Hash combine(Hash a, Hash b, int len) const {
        for (int j : {0, 1}) a[j] = (a[j] * power[len][j] + b[j]) % mod[j];
        return a;
    }
    Hash get(int l, int r) const {
        return combine({mod[0] - h[l][0], mod[1] - h[l][1]}, {h[r][0], h[r][1]}, r - l);
    }
};

signed main() {
    StringHash h("aba");
    cout << (h.get(0, 1) == h.get(2, 3));
}
```

<a id="a133"></a>

### 04.02　大模数单哈希

[`string/wide_hash.hpp`](algo/string/wide_hash.hpp) · 19 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　用单个大模数维护子串哈希。
- **复杂度**　预处理时间和空间 O(n)，取值或拼接 O(1)。
- **限制**　按字节编码，存在碰撞。拼接时右串长度不超过预处理长度。
- **接口**　WideHash(s)，get(l,r)，combine(a,b,len_b)。
- **思路**　乘法提升到 u128。以模数减前缀哈希为左段，接上右端前缀，合并计算后只取一次模。
- **测试**　[string_matching](tests/string_matching.cpp)

```cpp
struct WideHash {
    static constexpr int mod = 9000000000032007943LL;
    static constexpr u128 base = 1709;
    vector<int> h, power;
    explicit WideHash(string_view s) : h(s.size() + 1), power(h.size()) {
        power[0] = 1;
        for (int i = 0; i < ssize(s); ++i) {
            h[i + 1] = (h[i] * base + (unsigned char)s[i] + 1) % mod;
            power[i + 1] = power[i] * base % mod;
        }
    }
    int combine(int a, int b, int len) const { return ((u128)a * power[len] + b) % mod; }
    int get(int l, int r) const { return combine(mod - h[l], h[r], r - l); }
};

signed main() {
    WideHash h("abc");
    cout << h.combine(h.get(0, 1), h.get(1, 3), 2);
}
```

<a id="a134"></a>

### 04.03　前缀函数

[`string/prefix_function.hpp`](algo/string/prefix_function.hpp) · 15 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求每个前缀的最长相等真前后缀长度。
- **复杂度**　时间 O(n)，除答案外 O(1)。
- **限制**　字符串从 0 开始，可有任意字节。空串返回空数组。
- **接口**　prefix_function(s) 返回 p，第 i 项对应长度 i+1 的前缀。
- **思路**　失配沿较短的真前后缀回退。退到 0 仍失配时，直接找到下一个与首字节相同的位置，跳过的答案全是 0。
- **推导**　失配后只需考察当前匹配的真前后缀。这些候选沿 p[j−1] 构成严格下降的链，回退总量不超过匹配长度增长总量。
- **测试**　[string_matching](tests/string_matching.cpp)

```cpp
vector<int> prefix_function(string_view s) {
    vector<int> p(s.size());
    for (size_t i = 1, j = 0; i < s.size();) {
        while (j && s[i] != s[j]) j = p[j - 1];
        if (s[i] == s[j])
            p[i++] = ++j;
        else
            i = s.find(s[0], i + 1);
    }
    return p;
}

signed main() {
    auto p = prefix_function("ababa");
}
```

<a id="a135"></a>

### 04.04　KMP 匹配

[`string/kmp.hpp`](algo/string/kmp.hpp) · 33 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　枚举文本中所有匹配起点，允许重叠。
- **复杂度**　时间 O(n+m)，除输出外空间 O(m)，m 为模式长度。
- **限制**　按字节匹配，空模式返回 0 到 n。
- **接口**　kmp(s,t) 返回模式串 t 在文本 s 中所有起点，按升序排列。
- **思路**　起点 i 已匹配 j 个字节，下一次保留 k=p[j−1] 个，起点移动 j−k。一个也没匹配时直接跳到下一个可能的首字节。
- **推导**　空模式也让起点 i 逐次增加。非空模式在 j=0 时用 find 跳过首字节失配段。未找到返回 npos，所以 i 用 size_t，且提前排除模式更长的情形以防无符号减法下溢。
- **测试**　[string_matching](tests/string_matching.cpp) · [string_prefix](tests/string_prefix.cpp)

```cpp
vector<int> prefix_function(string_view s) {
    vector<int> p(s.size());
    for (size_t i = 1, j = 0; i < s.size();) {
        while (j && s[i] != s[j]) j = p[j - 1];
        if (s[i] == s[j])
            p[i++] = ++j;
        else
            i = s.find(s[0], i + 1);
    }
    return p;
}

vector<int> kmp(string_view s, string_view t) {
    if (t.size() > s.size()) return {};
    auto p = prefix_function(t);
    vector<int> ans;
    if (t.empty()) ans.reserve(s.size() + 1);
    for (size_t i = 0, j = 0; i <= s.size() - t.size();) {
        while (j < t.size() && s[i + j] == t[j]) ++j;
        if (j == t.size()) ans.push_back(i);
        if (j) {
            size_t k = p[j - 1];
            i += j - k;
            j = k;
        } else
            i = t.empty() ? i + 1 : s.find(t[0], i + 1);
    }
    return ans;
}

signed main() {
    auto pos = kmp("aaaa", "aa");
}
```

<a id="a136"></a>

### 04.05　可撤销 KMP 自动机

[`string/kmp_automaton.hpp`](algo/string/kmp_automaton.hpp) · 57 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　维护动态前缀函数，处理独立追加询问。
- **复杂度**　建表 O(n)，追加、撤销 O(1)，长 m 的询问 O(m)。表占 O(n)，询问除答案外 O(1)。
- **限制**　限小写字母，永久串长不超过 INT32_MAX。空串也能询问，空串撤销无效。
- **接口**　KmpAutomaton(s)，append(c) 返回新增前缀的 fail，pop() 撤销，query(t) 只读返回临时后缀的 fail 序列。step(i,x) 的 x 为 0 至 25。
- **思路**　转移用三层三叉表。每次仅复制失配行的一个路径，改动边的旧值就是新增的 fail。临时追加在表外只沿本次答案回退。
- **推导**　第 i 行含长度 i−1 的转移，0 行全空。back 比 fail 大一，用来选失配行。字符分三位三进制数，每行共 10 个 32 位编号。询问时若已匹配到基串末尾，需先尝试临时串首字符，只有首次追加例外。
- **测试**　[string_matching](tests/string_matching.cpp) · [string_prefix](tests/string_prefix.cpp)
- **整题**　[string_prefix](examples/string_prefix.cpp)

```cpp
struct KmpAutomaton {
    // 第 i 行保存状态 i-1 的转移，0 号行全空。每次复制三层三叉表的一条路径。
    struct Row {
        array<int32_t, 3> a{}, b{}, c{};
        int32_t back = 0;
    };
    deque<Row> go{{}};

    explicit KmpAutomaton(string_view s = {}) {
        for (char c : s) append(c);
    }

    int step(int i, int x) const {
        int u = i + 1 < ssize(go) ? i + 1 : go.back().back;
        u = go[u].a[x / 9];
        u = go[u].b[x / 3 % 3];
        return go[u].c[x % 3];
    }

    int append(char c) {
        assert('a' <= c && c <= 'z');
        int x = c - 'a', n = go.size();
        if (n > INT32_MAX) throw length_error("KmpAutomaton");
        auto a = go[go.back().back].a;
        auto b = go[exchange(a[x / 9], n)].b;
        auto y = go[exchange(b[x / 3 % 3], n)].c;
        int p = exchange(y[x % 3], n);
        go.push_back({a, b, y, static_cast<int32_t>(p + 1)});
        return p;
    }

    void pop() {
        if (go.size() > 1) go.pop_back();
    }

    vector<int> query(string_view t) const {
        // 只在临时后缀上沿本次结果回退，其余失配交给原表。
        int n = ssize(go) - 1, j = n;
        vector<int> p(t.size());
        for (int i = 0; i < ssize(t); ++i) {
            char c = t[i];
            assert('a' <= c && c <= 'z');
            while (j > n && t[j - n] != c) j = p[j - n - 1];
            if (i && j >= n && t[j - n] == c)
                ++j;
            else
                j = step(j, c - 'a');
            p[i] = j;
        }
        return p;
    }
};

signed main() {
    KmpAutomaton k("aba");
    auto pi = k.query("ba");
}
```

<a id="a137"></a>

### 04.06　Z 函数与扩展匹配

[`string/z_function.hpp`](algo/string/z_function.hpp) · 27 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求各后缀与模式串的最长公共前缀。
- **复杂度**　文本长 n，时间 O(n)，除答案外 O(1)，无需预扫模式。
- **限制**　按字节匹配，支持零字节与空串。自身比较且非空时 z[0] 等于串长。
- **接口**　z_function(s) 与自身比较，z_function(s,p) 与模式 p 比较。空模式可传 ""。
- **思路**　令 k 为文本当前连续首字节数与模式开头重复数的较小值。只在该段还剩 k 个字节时延伸。最长匹配起点 b 在 [l,r) 左边，区间内借 z[b+i−l]。严格刷新纪录时换 b 并丢弃区间。
- **推导**　区间非空时 b&lt;l，且 r−l≤z[b]，所以借用的位置已算完。若连续三次刷新纪录的起点为 x、y、w，第一次长度必小于 w−x，否则两段重叠周期可推出第一次还能再匹配一个字符。故丢弃区间的总长度不超过 2n，等长不能重置。
- **测试**　[string_matching](tests/string_matching.cpp) · [string_prefix](tests/string_prefix.cpp)

```cpp
vector<int> z_function(string_view s, optional<string_view> t = {}) {
    auto p = t.value_or(s);
    int n = s.size(), m = p.size();
    vector<int> z(n);
    if (p.empty()) return z;
    for (int i = 0, b = 0, l = 0, r = 0; i < n; ++i) {
        if (s[i] != p[0]) continue;
        // 首字节连续匹配 k 次。文本段多出的起点只能匹配 k。
        int k = 1;
        while (k < min(m, n - i) && s[i + k] == p[0] && p[k] == p[0]) ++k;
        while (i + k < n && s[i + k] == p[0]) z[i++] = k;
        int j = i + k < r ? min(r - i, z[b + i - l]) : k;
        if (!i && !t) j = n;
        while (j < m && i + j < n && s[i + j] == p[j]) ++j;
        if (j > z[b])
            b = i, r = 0;
        else if (i + j > r)
            l = i, r = i + j;
        z[i] = j;
        while (--k) z[++i] = k;
    }
    return z;
}

signed main() {
    auto z = z_function("abaab", "aba");
}
```

<a id="a138"></a>

### 04.07　字典树

[`string/trie.hpp`](algo/string/trie.hpp) · 57 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　存储单词、精确计数和前缀权值。
- **复杂度**　串长 m，查询 O(1+m)，插入摊还 O(1+m+26b)，b 为新分叉数。S 个点、B 个分叉占 O(S+26B) 空间。
- **限制**　小写字母，允许空串和重复串。节点编号 ≤ INT32_MAX，前缀与终点权值要能用 int 表示。
- **接口**　Trie，insert(s,w) 增加权值并返回终点，find(s) 缺失返回 -1，count(s) 取终点权值，tr[u].pass 为前缀权值和。
- **思路**　单个孩子直接存字符和编号，出现第二个孩子才分配 26 个转移，并迁移旧边。节点编号始终不变。
- **推导**　从 u 沿字符 c 走一步用 step(u,c)，没有边返回 0。整串查找从 0 号根出发，失败返回 −1，空串合法。每个分叉至少有两条出边，转移表行数不超过总边数的一半。
- **测试**　[string_aho](tests/string_aho.cpp) · [string_matching](tests/string_matching.cpp) · [string_trie](tests/string_trie.cpp)

```cpp
struct Trie {
    struct Node {
        int32_t to = 0; // 正数为独子，负数为转移行的相反数。
        char c = 0;
        int terminal = 0, pass = 0;
    };
    vector<Node> tr{{}};
    vector<array<int32_t, 26>> row{{}};
    int step(int u, char c) const {
        assert('a' <= c && c <= 'z');
        auto& t = tr[u];
        return t.to < 0 ? row[-t.to][c - 'a'] : t.c == c ? t.to : 0;
    }
    int insert(string_view s, int w = 1) {
        int u = 0;
        tr[u].pass += w;
        for (char c : s) {
            int v = step(u, c);
            if (!v) {
                if (tr.size() > INT32_MAX) throw length_error("Trie");
                if (tr.size() == tr.capacity())
                    tr.reserve(tr.size() + max(s.size(), tr.size()));
                auto& t = tr[u];
                v = tr.size();
                if (t.to > 0) {
                    row.emplace_back();
                    row.back()[t.c - 'a'] = t.to;
                    t.to = 1 - ssize(row);
                }
                if (!t.to)
                    t.c = c, t.to = v;
                else
                    row[-t.to][c - 'a'] = v;
                tr.emplace_back();
            }
            tr[u = v].pass += w;
        }
        tr[u].terminal += w;
        return u;
    }
    int find(string_view s) const {
        int u = 0;
        for (char c : s)
            if (!(u = step(u, c))) return -1;
        return u;
    }
    int count(string_view s) const {
        int u = find(s);
        return u < 0 ? 0 : tr[u].terminal;
    }
};

signed main() {
    Trie t;
    t.insert("ac");
    cout << t.count("ac");
}
```

<a id="a139"></a>

### 04.08　动态 01 Trie 与最小化最大异或值

[`string/xor_trie.hpp`](algo/string/xor_trie.hpp) · 74 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　支持重复值插删、最大异或与异或极小极大值。
- **复杂度**　插入摊还、删除与查找 O(B)，minimax O(1)。历史同时存在的不同值峰值为 D，空间 O(1+D)。
- **限制**　仅取低 B 位，1 ≤ B ≤ 64。每个键的重数在有符号 64 位内，节点下标小于 2^57。
- **接口**　XorTrie(B)，add(x) 插入一份，add(x,-1) 删一份并返回是否成功。count(x) 返回重数，max_xor(x) 在空集无值，minimax() 空集为 0。
- **思路**　只存真实分叉，兄弟相邻并成对回收。分叉位必使一侧异或为 1，令较小子答案对应的一侧承担这一位。
- **推导**　新键先按分叉位找到叶子，最高异位 b 决定新分叉的高度。子树 minimax 的最高位就是该子树的分叉位，低于 b 的整棵子树应移到新分叉下。每次更新沿路径上推，答案不变即可停。
- **测试**　[string_bits](tests/string_bits.cpp) · [string_trie](tests/string_trie.cpp)
- **整题**　[string_minimax](examples/string_minimax.cpp) · [string_xor](examples/string_xor.cpp)

```cpp
struct XorTrie {
    // 叶子存键和负重数，分叉存 minimax 及 (左孩子 << 6 | 分叉位)。兄弟相邻。
    struct Node {
        u64 x;
        int c;
    };
    vector<Node> tr{{}, {}};
    u64 mask;
    int spare = 0;
    explicit XorTrie(int bits = 64) {
        assert(1 <= bits && bits <= 64);
        mask = ~0ULL >> (64 - bits);
    }
    u64 minimax(int p = 1) const { return tr[p].c > 0 ? tr[p].x : 0; }
    pair<int, int> find(u64 x, int* path = nullptr) const {
        int p = 1, h = 0;
        while (tr[p].c > 0) {
            if (path) path[h++] = p;
            int i = tr[p].c;
            p = (i >> 6) + ((x >> (i & 63)) & 1);
        }
        return {p, h};
    }
    // d 取 ±1。沿叶上溯至第一个比最高异位更高的分叉。
    bool add(u64 x, int d = 1) {
        assert(d == 1 || d == -1);
        int path[64];
        x &= mask;
        auto [p, h] = find(x, path);
        if (!tr[p].c || tr[p].x == x) {
            if (!tr[p].c && d < 0) return false;
            tr[p] = {x, tr[p].c - d};
            if (tr[p].c || !h) return true;
            int q = path[--h], i = tr[q].c >> 6;
            tr[q] = tr[p ^ 1];
            tr[i].c = exchange(spare, i);
        } else {
            if (d < 0) return false;
            u64 b = bit_floor(x ^ tr[p].x);
            while (h && tr[path[h - 1]].x < b) p = path[--h];
            if (!spare) {
                spare = tr.size();
                if (spare > (LLONG_MAX >> 6)) throw length_error("XorTrie");
                tr.resize(spare + 2);
            }
            int i = exchange(spare, tr[spare].c), j = i + bool(x & b);
            tr[j] = {x, -1};
            tr[j ^ 1] = tr[p];
            tr[p] = {b, (i << 6) | countr_zero(b)};
        }
        while (h) {
            auto& [s, c] = tr[path[--h]];
            int i = c >> 6;
            u64 v = (1ULL << (c & 63)) + min(minimax(i), minimax(i + 1));
            if (s == v) break;
            s = v;
        }
        return true;
    }
    int count(u64 x) const {
        auto a = tr[find(x).first];
        return a.x == (x & mask) ? -a.c : 0;
    }
    optional<u64> max_xor(u64 x) const {
        if (!tr[1].c) return nullopt;
        return (tr[find(~x).first].x ^ x) & mask;
    }
};

signed main() {
    XorTrie t;
    t.add(7);
    cout << *t.max_xor(2);
}
```

<a id="a140"></a>

### 04.09　可合并的低位压缩 Trie

[`string/carry_trie.hpp`](algo/string/carry_trie.hpp) · 121 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　多个可合并集合各自支持整体加一和异或和。
- **复杂度**　计数、删除、加一 O(B)，插入摊还 O(B)，取和 O(1)，合并 O(1+d₁+d₂)，d 为不同键数。池空间 O(D+1)，D 为各树不同键数之和的峰值。
- **限制**　取低 B 位，1 ≤ B ≤ 64。根初值 0，重数在有符号 64 位内，池下标不超过 UINT_MAX。两树不共享节点。
- **接口**　CarryTrie&lt;B&gt;，insert(root,x)，erase(root,x)，count(root,x)，increment(root)，sum(root)，merge(x,y) 将 y 并入 x 后清空 y。
- **思路**　公共低位后补 1 记分叉。兄弟连续，交换只翻一位。进位穿过分叉时只递归原 1 侧，返回异或变化。同层合并先回收再递归。
- **推导**　删空一侧时，用父亲的公共段和剩下的边恢复低位。d 个不同键恰占 d 对槽，合并前先释放右根。每次非空递归至少合掉一个共有低位前缀，从空集开始的 M 次操作共 O(MB)。
- **测试**　[string_carry](tests/string_carry.cpp) · [string_trie](tests/string_trie.cpp)

```cpp
template <int Bits = 64> struct CarryTrie {
    static_assert(1 <= Bits && Bits <= 64);
    using Word = conditional_t<Bits <= 32, unsigned, u64>;
    static constexpr u64 mask = ~0ULL >> (64 - Bits);
    struct Node {
        Word x, s;
        // 叶为重数。分叉为 2*位号 + 奇偶 - 128*(零儿子+1)。
        int f;
        Word bit() const { return f < 0 ? Word(1) << ((f >> 1) & 63) : 0; }
        int child() const { return ~f >> 7; }
    };
    vector<Node> tr;
    int spare = 0;
    // 兄弟占一对，返回奇数槽。根 0 表空，内部可用第 0 槽。
    int make(Node a, Node b) {
        int p = spare;
        if (p)
            spare = tr[p].f;
        else {
            if (tr.size() >= UINT_MAX) throw length_error("CarryTrie");
            p = ssize(tr) + 1;
            tr.resize(p + 1);
        }
        tr[p - 1] = a;
        tr[p] = b;
        return p;
    }
    void drop(int p) { tr[p | 1].f = exchange(spare, p | 1); }
    Word sum(int p) const { return p ? tr[p].s : 0; }
    void join(int k, Node q, Word v = 1) {
        auto& p = tr[k];
        Word a = p.bit(), b = q.bit();
        if (a - 1 > b - 1) swap(p, q), swap(a, b);
        // 比 v 更低的位由祖先维护，孩子里的值允许过期。
        Word d = (p.x ^ q.x) & (a - v);
        if (d) {
            d &= -d;
            Node w{(p.x & (d - 1)) | d, p.s ^ q.s, (p.f ^ q.f) & 1};
            int i = bool(p.x & d);
            w.f += 2 * countr_zero(d) - 128 * (make(p, q) + i);
            tr[k] = w; // make 可能扩容，此时不可再读 p。
            return;
        }
        p.s ^= q.s;
        if (!a) {
            p.f += q.f;
            return;
        }
        p.f ^= q.f & 1;
        int u = p.child();
        if (a != b) return join(u ^ bool(q.x & a), q, 2 * a);
        int t = q.child();
        Node x = tr[t], y = tr[t ^ 1];
        drop(t);
        join(u, x, 2 * a);
        join(u ^ 1, y, 2 * a);
    }
    void merge(int& x, int& y) {
        assert(!x || x != y);
        if (!x) swap(x, y);
        if (y) {
            Node q = tr[y];
            drop(exchange(y, 0));
            join(x, q);
        }
    }
    void insert(int& p, Word x) {
        x &= mask;
        Node q{x, x, 1};
        if (p) return join(p, q);
        p = make({}, q);
    }
    int count(int p, Word x, Word v = 1) const {
        if (!p && v == 1) return 0;
        auto& t = tr[p];
        Word b = t.bit();
        if ((t.x ^ x) & mask & (b - v)) return 0;
        return b ? count(t.child() ^ bool(x & b), x, 2 * b) : t.f;
    }
    bool erase(int& p, Word x, Word v = 1) {
        if (!p && v == 1) return false;
        auto& t = tr[p];
        Word b = t.bit();
        if ((t.x ^ x) & mask & (b - v)) return false;
        if (b) {
            int q = t.child() ^ bool(x & b);
            if (!erase(q, x, 2 * b)) return false;
            if (!tr[q].f) {
                t.x = (t.x ^ (x & b)) | (tr[q ^ 1].x & -(2 * b));
                t.f = tr[q ^ 1].f;
                drop(q);
            } else
                t.f ^= 1;
        } else if (!--t.f && v == 1)
            drop(exchange(p, 0));
        t.s ^= x & mask;
        return true;
    }
    Word increment(int p, Word v = 1) {
        if (!p && v == 1) return 0;
        auto& t = tr[p];
        Word b = t.bit(), x = exchange(t.x, (t.x + v) & mask);
        Word d = (t.f & 1) ? (x ^ t.x) : 0;
        if (b && !(t.x & b)) {
            t.x = b;
            t.f ^= 128;
            d = (d & (2 * b - 1)) ^ increment(t.child(), 2 * b);
        }
        t.s ^= d;
        return d;
    }
};

signed main() {
    CarryTrie<21> t;
    int r = 0;
    t.insert(r, 3);
    t.increment(r);
    assert(t.count(r, 4) == 1);
    cout << t.sum(r);
}
```

<a id="a141"></a>

### 04.10　树上邻域加一与异或和

[`string/neighborhood_xor.hpp`](algo/string/neighborhood_xor.hpp) · 172 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　对一个点的所有邻点加一，支持单点增减和邻域异或查询。
- **复杂度**　建树 O(nB)，空间 O(n)，更新摊还 O(B)，取值与查询 O(1)。
- **限制**　1 ≤ B ≤ 64，运算按 2^B 取模。点权为从 1 开始的 u64 数组，池下标不超过 UINT_MAX。
- **接口**　NeighborhoodXor&lt;B&gt;(g,a,start)，g 为无向树，根默认取 1，add(u,delta)，increment_neighbors(u)，value(u)，query(u)。
- **思路**　父亲另改单点。度数至多 16 时，更新沿孩子链扫描，查询直接取孩子异或和。更高的度数用偏移和低位 Trie 同步整体加一。
- **推导**　邻域不含本点。单点改值只影响父亲的孩子集合。若改的是父亲，还要更新祖父的集合。没有 Trie 的孩子直接读底值，有 Trie 才加父亲的偏移。0 号占位的权值要先清零。
- **测试**　[string_carry](tests/string_carry.cpp) · [string_trie](tests/string_trie.cpp)
- **整题**　[string_neighbors](examples/string_neighbors.cpp)

```cpp
template <int Bits = 64> struct CarryTrie {
    static_assert(1 <= Bits && Bits <= 64);
    using Word = conditional_t<Bits <= 32, unsigned, u64>;
    static constexpr u64 mask = ~0ULL >> (64 - Bits);
    struct Node {
        Word x, s;
        // 叶为重数。分叉为 2*位号 + 奇偶 - 128*(零儿子+1)。
        int f;
        Word bit() const { return f < 0 ? Word(1) << ((f >> 1) & 63) : 0; }
        int child() const { return ~f >> 7; }
    };
    vector<Node> tr;
    int spare = 0;
    // 兄弟占一对，返回奇数槽。根 0 表空，内部可用第 0 槽。
    int make(Node a, Node b) {
        int p = spare;
        if (p)
            spare = tr[p].f;
        else {
            if (tr.size() >= UINT_MAX) throw length_error("CarryTrie");
            p = ssize(tr) + 1;
            tr.resize(p + 1);
        }
        tr[p - 1] = a;
        tr[p] = b;
        return p;
    }
    void drop(int p) { tr[p | 1].f = exchange(spare, p | 1); }
    Word sum(int p) const { return p ? tr[p].s : 0; }
    void join(int k, Node q, Word v = 1) {
        auto& p = tr[k];
        Word a = p.bit(), b = q.bit();
        if (a - 1 > b - 1) swap(p, q), swap(a, b);
        // 比 v 更低的位由祖先维护，孩子里的值允许过期。
        Word d = (p.x ^ q.x) & (a - v);
        if (d) {
            d &= -d;
            Node w{(p.x & (d - 1)) | d, p.s ^ q.s, (p.f ^ q.f) & 1};
            int i = bool(p.x & d);
            w.f += 2 * countr_zero(d) - 128 * (make(p, q) + i);
            tr[k] = w; // make 可能扩容，此时不可再读 p。
            return;
        }
        p.s ^= q.s;
        if (!a) {
            p.f += q.f;
            return;
        }
        p.f ^= q.f & 1;
        int u = p.child();
        if (a != b) return join(u ^ bool(q.x & a), q, 2 * a);
        int t = q.child();
        Node x = tr[t], y = tr[t ^ 1];
        drop(t);
        join(u, x, 2 * a);
        join(u ^ 1, y, 2 * a);
    }
    void merge(int& x, int& y) {
        assert(!x || x != y);
        if (!x) swap(x, y);
        if (y) {
            Node q = tr[y];
            drop(exchange(y, 0));
            join(x, q);
        }
    }
    void insert(int& p, Word x) {
        x &= mask;
        Node q{x, x, 1};
        if (p) return join(p, q);
        p = make({}, q);
    }
    int count(int p, Word x, Word v = 1) const {
        if (!p && v == 1) return 0;
        auto& t = tr[p];
        Word b = t.bit();
        if ((t.x ^ x) & mask & (b - v)) return 0;
        return b ? count(t.child() ^ bool(x & b), x, 2 * b) : t.f;
    }
    bool erase(int& p, Word x, Word v = 1) {
        if (!p && v == 1) return false;
        auto& t = tr[p];
        Word b = t.bit();
        if ((t.x ^ x) & mask & (b - v)) return false;
        if (b) {
            int q = t.child() ^ bool(x & b);
            if (!erase(q, x, 2 * b)) return false;
            if (!tr[q].f) {
                t.x = (t.x ^ (x & b)) | (tr[q ^ 1].x & -(2 * b));
                t.f = tr[q ^ 1].f;
                drop(q);
            } else
                t.f ^= 1;
        } else if (!--t.f && v == 1)
            drop(exchange(p, 0));
        t.s ^= x & mask;
        return true;
    }
    Word increment(int p, Word v = 1) {
        if (!p && v == 1) return 0;
        auto& t = tr[p];
        Word b = t.bit(), x = exchange(t.x, (t.x + v) & mask);
        Word d = (t.f & 1) ? (x ^ t.x) : 0;
        if (b && !(t.x & b)) {
            t.x = b;
            t.f ^= 128;
            d = (d & (2 * b - 1)) ^ increment(t.child(), 2 * b);
        }
        t.s ^= d;
        return d;
    }
};

template <int Bits = 64> struct NeighborhoodXor {
    CarryTrie<Bits> trie;
    // root 为正时 shift 是偏移，否则 -root 为孩子链首，shift 缓存孩子异或。
    vector<int> parent, root, link;
    vector<typename CarryTrie<Bits>::Word> base, shift;
    NeighborhoodXor(const vector<vector<int>>& g, const vector<u64>& a, int start = 1)
        : parent(g.size()), root(g.size()), link(g.size()), base(a.begin(), a.end()),
          shift(g.size()) {
        if (g.size() <= 1) return;
        base[0] = 0;
        // 未处理点借用 root 串成栈。
        while (start) {
            int u = start;
            start = exchange(root[u], 0);
            for (int v : g[u])
                if (v != parent[u]) {
                    parent[v] = u;
                    root[v] = exchange(start, v);
                    if (g[u].size() <= 16)
                        link[v] = -exchange(root[u], -v), shift[u] ^= base[v];
                    else
                        trie.insert(root[u], a[v]);
                }
        }
    }
    u64 value(int u) const {
        int p = parent[u];
        return (base[u] + (root[p] > 0 ? shift[p] : 0)) & trie.mask;
    }
    u64 query(int u) const {
        auto s = root[u] > 0 ? trie.sum(root[u]) : shift[u];
        return (s ^ value(parent[u])) & trie.mask;
    }
    void add(int u, u64 d) {
        int p = parent[u];
        auto x = exchange(base[u], base[u] + d);
        if (root[p] > 0)
            trie.erase(root[p], x + shift[p]), trie.insert(root[p], base[u] + shift[p]);
        else
            shift[p] ^= x ^ base[u];
    }
    void increment_neighbors(int u) {
        if (root[u] > 0)
            ++shift[u], trie.increment(root[u]);
        else {
            u64 s = 0;
            for (int v = -root[u]; v; v = link[v]) s ^= ++base[v];
            shift[u] = s;
        }
        if (parent[u]) add(parent[u], 1);
    }
};

signed main() {
    NeighborhoodXor<32> t({{}, {2}, {1}}, {0, 1, 2});
    t.increment_neighbors(1);
    assert(t.value(2) == 3);
    cout << t.query(1);
}
```

<a id="a142"></a>

### 04.11　子树距离加权异或和

[`string/subtree_distance_xor.hpp`](algo/string/subtree_distance_xor.hpp) · 47 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　对每个子树根 u，计算子树内所有点 v 的点权加距离后的异或和。
- **复杂度**　最大深度 H，时间 O(n min(B,log(H+2)))，除输出外空间 O(1+min(H,2^(B−1)))。
- **限制**　p 是单棵树的父亲数组，根的父亲为 0，点权从 1 开始。边长为一，1 ≤ B ≤ 64，按 2^B 取模。
- **接口**　subtree_distance_xor&lt;B&gt;(p,a) 返回按原编号排列的 u64 数组。已有树剖时传 h.parent。
- **思路**　借答案数组存先序后继，入点即释放。键为权加深度。向父亲转移时，第 k 位恰在键与父亲深度的低 k 位相同时翻转。进入、退出各读一次余数奇偶表。
- **推导**　沿父链找到已接入点，倒序把新点插到父亲之后。若题目保证父亲编号较小，置好尾哨兵后依次写 ans[i] = exchange(ans[p[i]], i) 即可。叶子没有后代，出入两次读取相消。
- **测试**　[string_carry](tests/string_carry.cpp) · [string_trie](tests/string_trie.cpp)
- **整题**　[string_subtree](examples/string_subtree.cpp)

```cpp
// 子树内 a[v]+dist(u,v) 的异或和，边长为一。
template <int Bits = 64>
vector<u64> subtree_distance_xor(const vector<int>& p, const vector<u64>& a) {
    static_assert(1 <= Bits && Bits <= 64);
    constexpr u64 mask = ~0ULL >> (64 - Bits);
    vector<conditional_t<Bits <= 32, unsigned, u64>> t;
    vector<u64> ans(max<int>(1, ssize(p)));
    // t[r] 第 k 位存低 k 位为 r 的键的个数奇偶。相同余数一次处理。
    auto parity = [&](u64 x, bool add = false) {
        u64 s = 0;
        for (u64 z = x, m = mask; m && (x ^ z) < t.size(); z &= z - 1) {
            u64 b = (z ^ (z - 1)) & m;
            auto& r = t[x ^ z];
            if (add) r ^= b;
            s |= r & b;
            m ^= b;
        }
        return s;
    };
    // 已接入点暂存 DFS 后继。沿父链补齐缺点，倒序插到父亲紧后。
    ans[0] = ans.size();
    for (int i = 1; i < ssize(p); ++i) {
        int v = 0;
        for (int u = i; !ans[u]; u = p[u]) ans[u] = exchange(v, u);
        while (v) v = exchange(ans[v], exchange(ans[p[v]], v));
    }
    size_t h = 0;
    for (int u = exchange(ans[0], 0), v; u < ssize(ans); u = v) {
        v = exchange(ans[u], 0);
        int stop = v < ssize(ans) ? p[v] : 0;
        if (u == stop) ans[u] = parity(h++);
        while (u != stop) {
            t.resize(min<size_t>(h, 1ULL << (Bits - 1)));
            ans[u] ^= a[u] & mask;
            parity(a[u] + h, true);
            if (p[u]) ans[p[u]] ^= ans[u];
            u = p[u];
            if (u != stop) ans[u] ^= parity(--h);
        }
    }
    return ans;
}

signed main() {
    auto ans = subtree_distance_xor<32>({0, 0, 1}, {0, 1, 2});
    assert(ans[1] == 2 && ans[2] == 2);
}
```

<a id="a143"></a>

### 04.12　可持久化 01 Trie

[`string/persistent_trie.hpp`](algo/string/persistent_trie.hpp) · 84 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在追加序列的任意历史区间计数或查询最大异或。
- **复杂度**　追加摊还 O(B)，查询 O(B)。空间 O(n+S)，S 为写入的异侧位置数，至多 nB。指定 capacity 时另预留 B×capacity 个位置。
- **限制**　只取低 B 位，1 ≤ B ≤ 64。序列从 1 开始，闭区间。n ≤ INT32_MAX，各版异侧表的起始下标不超过 UINT32_MAX。
- **接口**　PersistentTrie(B,capacity)，append(x)，count(l,r,x) 计数，max_xor(l,r,x) 空区间无值。
- **思路**　当前前缀最近位置代表同侧，分叉位集只索引异侧的最近位置。异侧早于 l 就不能走。连续重复值共用整张表。
- **推导**　版本 i 保留第 i 个键到当前为止出现的次数。按最高失配位跳到异侧版本，即可找出指定键的最后出现位置。分别在 r 与 l−1 查找，前缀次数相减。区间最大异或只需右版本及左端点。
- **测试**　[string_bits](tests/string_bits.cpp) · [string_trie](tests/string_trie.cpp)

```cpp
struct PersistentTrie {
    // 版本号就是当前前缀的最近位置。只存与 x 异侧的最近版本，按高位到低位排列。
    struct Version {
        u64 x, split;
        unsigned first;
        int32_t cnt;
    };
    vector<Version> v{{}};
    vector<int32_t> tr;
    u64 mask;
    explicit PersistentTrie(int bits = 64, int capacity = 0) {
        assert(1 <= bits && bits <= 64 && capacity >= 0);
        if (capacity > INT32_MAX) throw length_error("PersistentTrie");
        mask = ~0ULL >> (64 - bits);
        tr.reserve(bits * capacity);
        v.reserve(capacity + 1);
    }
    int side(int r, u64 b) const {
        return tr[(int)v[r].first + popcount(v[r].split & -b) - 1];
    }
    void append(u64 x) {
        int r = ssize(v) - 1;
        if (r == INT32_MAX) throw length_error("PersistentTrie");
        x &= mask;
        if (v.back().x == x) {
            v.push_back(v.back());
            ++v.back().cnt;
            return;
        }
        unsigned first = tr.size();
        if (first != tr.size()) throw length_error("PersistentTrie");
        u64 split = 0, left = mask;

        while (r) {
            u64 b = bit_floor(x ^ v[r].x);
            // 比首次失配位高的分叉整段继承，失配位的异侧改指 r。
            u64 same = v[r].split & left;
            if (b) same &= -b - b;
            int k = (int)v[r].first + popcount(v[r].split & ~left);
            int n = popcount(same);
            split |= same | b;
            for (int i = 0; i < n; ++i) tr.push_back(tr[k + i]);
            if (!b) break;
            tr.push_back(r);
            r = v[r].split & b ? tr[k + n] : 0;
            left = b - 1;
        }
        v.push_back({x, split, first, v[r].cnt + 1});
    }

    int last(int i, u64 x, int l = 1) const {
        while (u64 b = bit_floor(v[i].x ^ x)) {
            if (!(v[i].split & b)) return 0;
            i = side(i, b);
            if (i < l) return 0;
        }
        return i;
    }
    int count(int l, int r, u64 x) const {
        if (l > r) return 0;
        x &= mask;
        int p = last(r, x, l);
        if (p < l) return 0;
        return v[p].cnt == 1 ? 1 : v[p].cnt - v[last(l - 1, x)].cnt;
    }
    optional<u64> max_xor(int l, int r, u64 x) const {
        if (l > r) return nullopt;
        u64 left = mask;
        // 当前版本的对应位已经相反时无需转向。
        while (u64 b = bit_floor(v[r].split & ~(v[r].x ^ x) & left)) {
            int q = side(r, b);
            if (q >= l) r = q;
            left = b - 1;
        }
        return (v[r].x ^ x) & mask;
    }
};

signed main() {
    PersistentTrie t(30, 2);
    t.append(7);
    t.append(7);
    cout << *t.max_xor(2, 2, 3);
}
```

<a id="a144"></a>

### 04.13　AC 多模式匹配

[`string/aho_corasick.hpp`](algo/string/aho_corasick.hpp) · 65 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　计算每个模式出现次数和带权匹配总数。
- **复杂度**　k 词总长 L，共 S 个状态。建表 O(1+L+k+26S)，空间 O(k+26S)。文本长 n，total 用 O(n+1)，occurrences 用 O(n+S+k)。
- **限制**　小写字母，空串匹配 n+1 次，重复词分别保留。权重省略或与词一一对应，最终答案在 int 范围，状态号 ≤ INT32_MAX。
- **接口**　AhoCorasick(patterns,weight)，权值默认为 1。occurrences(text) 按输入顺序返回次数，total(text) 返回加权和。
- **思路**　按深度扫描还未结束的模式，由失配状态复制整行。值小于本层末端的转移是继承边，改写真儿子时旧值正好是它的失配目标。
- **推导**　新增儿子的编号从 tr.size() 开始。完成当前层的转移和权值后再复制下一层，失配一定指向更小编号。每个新儿子取一条代表词的剩余链，同层各链互不相交，可用总长度估计所需容量的下界。
- **测试**　[string_matching](tests/string_matching.cpp)
- **整题**　[string_patterns](examples/string_patterns.cpp)

```cpp
struct AhoCorasick {
    struct Node {
        array<int32_t, 26> go{};
        u64 score = 0; // 中间权值按模 2^64 累加。
    };
    vector<Node> tr{{}};
    vector<int32_t> fail{0}, ends;

    static int symbol(char c) {
        assert('a' <= c && c <= 'z');
        return c - 'a';
    }
    explicit AhoCorasick(const vector<string>& words, const vector<int>& weight = {},
                         int first = 0)
        : ends(words.size() - first) {
        vector<int> active(ends.size());
        iota(active.begin(), active.end(), first);
        for (int d = 0; !active.empty(); ++d) {
            // 失配状态已完成，直接继承整行转移与后缀权值。
            while (tr.size() < fail.size()) tr.push_back(tr[fail[tr.size()]]);
            int m = 0;
            size_t cap = tr.size();
            for (int i : active) {
                auto& u = ends[i - first];
                if (d == ssize(words[i])) {
                    tr[u].score += weight.empty() ? 1 : weight[i];
                    continue;
                }
                auto& v = tr[u].go[symbol(words[i][d])];
                // 本层真儿子的编号从 tr.size() 起，旧值恰是失配目标。
                if (v < ssize(tr)) {
                    if (fail.size() > INT32_MAX) throw length_error("AhoCorasick");
                    cap += words[i].size() - d;
                    fail.push_back(v);
                    v = fail.size() - 1;
                }
                u = v;
                active[m++] = i;
            }
            // 同层新儿子的剩余路径两两不交，cap 是最终状态数的下界。
            if (fail.size() > tr.capacity()) tr.reserve(max(cap, 2 * tr.size()));
            active.resize(m);
        }
    }
    vector<int> occurrences(string_view s) const {
        vector<int> cnt(tr.size()), ans(ends.size());
        int u = 0;
        cnt[0] = 1;
        for (char c : s) ++cnt[u = tr[u].go[symbol(c)]];
        for (int i = ssize(tr) - 1; i; --i) cnt[fail[i]] += cnt[i];
        for (int i = 0; i < ssize(ans); ++i) ans[i] = cnt[ends[i]];
        return ans;
    }
    int total(string_view s) const {
        int u = 0;
        u64 ans = tr[0].score;
        for (char c : s) ans += tr[u = tr[u].go[symbol(c)]].score;
        return ans;
    }
};

signed main() {
    AhoCorasick ac({"a", "aa", "a"});
    auto cnt = ac.occurrences("aaa");
}
```

<a id="a145"></a>

### 04.14　二进制分组动态 AC 自动机

[`string/dynamic_aho.hpp`](algo/string/dynamic_aho.hpp) · 87 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在线增删模式并查询出现次数和。
- **复杂度**　q 次更新的总长加次数为 L，总更新时间 O(26L log(q+1))，单次可重建全部。查询 O(1+(n+1) log(q+1))，空间 O(1+26L)。
- **限制**　小写字母。各组自动机的状态编号不超过 INT32_MAX。删除记负权，不判断是否存在，保留全部更新。最终总权值在 int 内。
- **接口**　DynamicAho，add(s,delta) 增加权值，total(text) 查询所有组之和。
- **思路**　词与权重只存一份。第 q 次更新时，按 q 的末尾零位数弹出旧组，用历史最后 lowbit(q) 条一次重建。
- **推导**　每条记录再次重建时所在组至少翻倍。状态权值及各组答案按模 2 的 64 次幂累加，最后按 GNU++20 转回有符号数，允许中途超界后相互抵消。
- **测试**　[string_aho](tests/string_aho.cpp) · [string_matching](tests/string_matching.cpp)
- **整题**　[string_dynamic_aho](examples/string_dynamic_aho.cpp)

```cpp
struct AhoCorasick {
    struct Node {
        array<int32_t, 26> go{};
        u64 score = 0; // 中间权值按模 2^64 累加。
    };
    vector<Node> tr{{}};
    vector<int32_t> fail{0}, ends;

    static int symbol(char c) {
        assert('a' <= c && c <= 'z');
        return c - 'a';
    }
    explicit AhoCorasick(const vector<string>& words, const vector<int>& weight = {},
                         int first = 0)
        : ends(words.size() - first) {
        vector<int> active(ends.size());
        iota(active.begin(), active.end(), first);
        for (int d = 0; !active.empty(); ++d) {
            // 失配状态已完成，直接继承整行转移与后缀权值。
            while (tr.size() < fail.size()) tr.push_back(tr[fail[tr.size()]]);
            int m = 0;
            size_t cap = tr.size();
            for (int i : active) {
                auto& u = ends[i - first];
                if (d == ssize(words[i])) {
                    tr[u].score += weight.empty() ? 1 : weight[i];
                    continue;
                }
                auto& v = tr[u].go[symbol(words[i][d])];
                // 本层真儿子的编号从 tr.size() 起，旧值恰是失配目标。
                if (v < ssize(tr)) {
                    if (fail.size() > INT32_MAX) throw length_error("AhoCorasick");
                    cap += words[i].size() - d;
                    fail.push_back(v);
                    v = fail.size() - 1;
                }
                u = v;
                active[m++] = i;
            }
            // 同层新儿子的剩余路径两两不交，cap 是最终状态数的下界。
            if (fail.size() > tr.capacity()) tr.reserve(max(cap, 2 * tr.size()));
            active.resize(m);
        }
    }
    vector<int> occurrences(string_view s) const {
        vector<int> cnt(tr.size()), ans(ends.size());
        int u = 0;
        cnt[0] = 1;
        for (char c : s) ++cnt[u = tr[u].go[symbol(c)]];
        for (int i = ssize(tr) - 1; i; --i) cnt[fail[i]] += cnt[i];
        for (int i = 0; i < ssize(ans); ++i) ans[i] = cnt[ends[i]];
        return ans;
    }
    int total(string_view s) const {
        int u = 0;
        u64 ans = tr[0].score;
        for (char c : s) ans += tr[u = tr[u].go[symbol(c)]].score;
        return ans;
    }
};

struct DynamicAho {
    vector<string> words;
    vector<int> weight;
    vector<AhoCorasick> groups;

    void add(string s, int delta = 1) {
        words.push_back(move(s));
        weight.push_back(delta);
        int n = words.size();
        // 末尾 lowbit(n) 条合成一组，进位只弹旧自动机。
        for (int x = n; !(x & 1); x >>= 1) groups.pop_back();
        groups.emplace_back(words, weight, n & (n - 1));
    }
    int total(string_view s) const {
        u64 ans = 0;
        for (auto& g : groups) ans += g.total(s);
        return ans;
    }
};

signed main() {
    DynamicAho ac;
    ac.add("aba");
    ac.add("aba", -1);
    cout << ac.total("ababa");
}
```

<a id="a146"></a>

### 04.15　倍增后缀数组

[`string/suffix_array.hpp`](algo/string/suffix_array.hpp) · 35 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　仅求非空后缀的字典序。
- **复杂度**　最坏时间 O(n log(n+1)+256)，空间 O(n+256)。
- **限制**　无符号字节序，n ≤ UINT32_MAX。位置和桶游标暂存为 32 位，返回时恢复比赛整数。
- **接口**　suffix_array(s) 返回从 0 开始的后缀起点排列。空串返回空数组。
- **思路**　上轮排列给出第二关键字次序，按第一关键字直接入桶。交换数组，旧排列改存新排名，分组时留下下轮桶首。
- **推导**　首段相等的不同后缀至少有 k 个字节。若恰好有 k 个，它应排在同组最前，故只须检查前一名是否到尾。若入桶没有改变排列，同组的相对顺序就等于同时右移 k 位后的顺序。重复右移，必遇到不同首段或空尾，次序已完全确定。
- **测试**　[string_suffix](tests/string_suffix.cpp)

```cpp
vector<int> suffix_array(string_view s) {
    int n = s.size();
    if (n > UINT32_MAX) throw length_error("suffix_array");
    vector<uint32_t> sa(n);
    {
        vector<uint32_t> r(n), t(n), h(max(n, 256LL));
        for (int i = 0; i < n; ++i) ++h[r[i] = (unsigned char)s[i]];
        partial_sum(h.begin(), h.begin() + 256, h.begin());
        for (int i = 0; i < n; ++i) sa[--h[r[i]]] = i;

        for (int k = 1; k < n; k *= 2) {
            auto put = [&](int x) { t[h[r[x]]++] = x; };
            for (int i = n - k; i < n; ++i) put(i);
            for (int x : sa)
                if (x >= k) put(x - k);
            if (t == sa) break;
            sa.swap(t);
            int m = 0;
            h[0] = t[sa[0]] = 0;
            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];
                if (r[x] != r[y] || x + k == n || r[x + k] != r[y + k]) h[++m] = i;
                t[y] = m;
            }
            if (m + 1 == n) break;
            r.swap(t);
        }
    }
    return {sa.begin(), sa.end()};
}

signed main() {
    auto sa = suffix_array("banana");
    cout << sa[0];
}
```

<a id="a147"></a>

### 04.16　Kasai 与逆排名

[`string/kasai.hpp`](algo/string/kasai.hpp) · 20 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从已有后缀序得到排名和相邻最长公共前缀。
- **复杂度**　时间 O(n)，输出共 2n 个整数，原地改写传入的副本。
- **限制**　sa 按无符号字节字典序排列所有非空后缀起点。rank 可用 vector&lt;int&gt;，n≤UINT32_MAX 时也可用 vector&lt;uint32_t&gt;。传 move(sa) 可省复制。
- **接口**　kasai(s,rank,sa) 写逆排列，返回 height。非空时 height[0] 为 0，其余项与前一名比较。
- **思路**　与后一名比较，最后一次读到这个后继时用 LCP 覆盖它。后继更大，不可能先结束。
- **推导**　两后缀共有 h 个字符，去掉首字符后仍有至少 h−1 个相同。较大的那个后缀右移后仍在右侧，因此新的直接后继至少匹配 h−1 个字符。没有后继时，带来的下界只能是 0。
- **测试**　[string_suffix](tests/string_suffix.cpp)

```cpp
vector<int> kasai(string_view s, auto& rank, vector<int> sa) {
    int n = s.size();
    rank.resize(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    if (n) sa[0] = 0;
    for (int i = 0, h = 0; i < n; ++i) {
        int r = rank[i] + 1;
        if (r == n) continue;
        while (i + h < n && s[i + h] == s[sa[r] + h]) ++h;
        sa[r] = h;
        if (h) --h;
    }
    return sa;
}

signed main() {
    vector<int> rank;
    auto h = kasai("aba", rank, {2, 0, 1});
    cout << h[1];
}
```

<a id="a148"></a>

### 04.17　后缀序、排名与不同子串

[`string/suffix_info.hpp`](algo/string/suffix_info.hpp) · 62 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　同时保留后缀序、逆排名、相邻 LCP，返回不同非空子串数。
- **复杂度**　默认建表 O(n log(n+1)+256)，已有排列时 O(n)，计数 O(n)，空间 O(n+256)。
- **限制**　无符号字节序，不含空后缀。默认倍增要求 n ≤ UINT32_MAX。
- **接口**　SuffixArray(s) 或 SuffixArray(s,order)，成员 sa、rank、height，distinct() 返回 i128。
- **思路**　按字典序加入每个后缀的所有非空前缀，前面出现过的长度恰为它与前一名的 LCP。
- **测试**　[string_suffix](tests/string_suffix.cpp)

```cpp
vector<int> suffix_array(string_view s) {
    int n = s.size();
    if (n > UINT32_MAX) throw length_error("suffix_array");
    vector<uint32_t> sa(n);
    {
        vector<uint32_t> r(n), t(n), h(max(n, 256LL));
        for (int i = 0; i < n; ++i) ++h[r[i] = (unsigned char)s[i]];
        partial_sum(h.begin(), h.begin() + 256, h.begin());
        for (int i = 0; i < n; ++i) sa[--h[r[i]]] = i;

        for (int k = 1; k < n; k *= 2) {
            auto put = [&](int x) { t[h[r[x]]++] = x; };
            for (int i = n - k; i < n; ++i) put(i);
            for (int x : sa)
                if (x >= k) put(x - k);
            if (t == sa) break;
            sa.swap(t);
            int m = 0;
            h[0] = t[sa[0]] = 0;
            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];
                if (r[x] != r[y] || x + k == n || r[x + k] != r[y + k]) h[++m] = i;
                t[y] = m;
            }
            if (m + 1 == n) break;
            r.swap(t);
        }
    }
    return {sa.begin(), sa.end()};
}

vector<int> kasai(string_view s, auto& rank, vector<int> sa) {
    int n = s.size();
    rank.resize(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    if (n) sa[0] = 0;
    for (int i = 0, h = 0; i < n; ++i) {
        int r = rank[i] + 1;
        if (r == n) continue;
        while (i + h < n && s[i + h] == s[sa[r] + h]) ++h;
        sa[r] = h;
        if (h) --h;
    }
    return sa;
}

struct SuffixArray {
    vector<int> sa, rank, height;
    explicit SuffixArray(string_view s, vector<int> order = {})
        : sa(order.empty() ? suffix_array(s) : move(order)), height(kasai(s, rank, sa)) {}

    i128 distinct() const {
        i128 n = sa.size();
        return n * (n + 1) / 2 - accumulate(height.begin(), height.end(), i128{});
    }
};

signed main() {
    SuffixArray a("banana");
    cout << a.height[1];
    i128 count = a.distinct();
}
```

<a id="a149"></a>

### 04.18　后缀 LCP 与子串比较

[`string/suffix_lcp.hpp`](algo/string/suffix_lcp.hpp) · 105 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　静态常数时间比较任意两个子串。
- **复杂度**　建表 O(n log(n+1)+256)，空间 O(n+b log(b+1)+256)，b 为 32 位块数。查询 O(1)。
- **限制**　无符号字节序，n ≤ UINT32_MAX。下标 n 表示空后缀，允许空子串。
- **接口**　SuffixLcp(s) 自持原串和 32 位逆排名 rank，lcp(i,j) 求后缀 LCP，compare(a,b,c,d) 比较两个半开区间，返回 -1、0 或 1。
- **思路**　先看首字节，只有相同才需按排名查 RMQ。原地改出的高度表移入 RMQ，原串和窄排名合计每字节占 5 字节。
- **推导**　拥有同一前缀的后缀在字典序中连续。若两后缀的排名为 x &lt; y，它们的最长公共前缀等于这两名之间所有相邻后缀公共前缀长度的最小值。同一个后缀要直接返回剩余长度。
- **测试**　[string_suffix](tests/string_suffix.cpp)
- **整题**　[graph_cyclic_words](examples/graph_cyclic_words.cpp)

```cpp
struct BlockRmq {
    vector<int> a;
    vector<uint32_t> mask;
    vector<vector<int>> st;

    BlockRmq(vector<int> v) : a(move(v)), mask(a.size()), st(1) {
        uint32_t s = 0;
        for (int i = 1; i < ssize(a); ++i) {
            s <<= 1;
            while (s && a[i - countr_zero(s)] >= a[i]) s &= s - 1;
            mask[i] = s |= 1;
            if (i % 32 == 0) st[0].push_back(inside(i - 31, i));
        }
        int n = st[0].size();
        for (int d = 1, k = 1; 2 * d <= n; d *= 2, ++k) {
            auto& t = st.emplace_back(n - 2 * d + 1);
            auto& p = st[k - 1];
            for (int i = 0; i < ssize(t); ++i) t[i] = min(p[i], p[i + d]);
        }
    }

    int inside(int l, int r) const { return a[l + countl_zero(mask[r] << (31 - r + l))]; }
    int query(int l, int r) const {
        if (r - l < 32) return inside(l, r);
        int x = (l - 1) / 32 + 1, y = (r - 1) / 32;
        int ans = min(inside(l, l + 31), inside(r - 31, r));
        if (x >= y) return ans;
        int k = bit_width((u64)(y - x)) - 1;
        return min({ans, st[k][x], st[k][y - (1LL << k)]});
    }
};

vector<int> suffix_array(string_view s) {
    int n = s.size();
    if (n > UINT32_MAX) throw length_error("suffix_array");
    vector<uint32_t> sa(n);
    {
        vector<uint32_t> r(n), t(n), h(max(n, 256LL));
        for (int i = 0; i < n; ++i) ++h[r[i] = (unsigned char)s[i]];
        partial_sum(h.begin(), h.begin() + 256, h.begin());
        for (int i = 0; i < n; ++i) sa[--h[r[i]]] = i;

        for (int k = 1; k < n; k *= 2) {
            auto put = [&](int x) { t[h[r[x]]++] = x; };
            for (int i = n - k; i < n; ++i) put(i);
            for (int x : sa)
                if (x >= k) put(x - k);
            if (t == sa) break;
            sa.swap(t);
            int m = 0;
            h[0] = t[sa[0]] = 0;
            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];
                if (r[x] != r[y] || x + k == n || r[x + k] != r[y + k]) h[++m] = i;
                t[y] = m;
            }
            if (m + 1 == n) break;
            r.swap(t);
        }
    }
    return {sa.begin(), sa.end()};
}

vector<int> kasai(string_view s, auto& rank, vector<int> sa) {
    int n = s.size();
    rank.resize(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    if (n) sa[0] = 0;
    for (int i = 0, h = 0; i < n; ++i) {
        int r = rank[i] + 1;
        if (r == n) continue;
        while (i + h < n && s[i + h] == s[sa[r] + h]) ++h;
        sa[r] = h;
        if (h) --h;
    }
    return sa;
}

struct SuffixLcp {
    string data;
    vector<uint32_t> rank;
    BlockRmq rmq;
    explicit SuffixLcp(string_view s) : data(s), rmq(kasai(s, rank, suffix_array(s))) {}

    int lcp(int i, int j) const {
        int n = rank.size();
        if (i == j) return n - i;
        if (i == n || j == n || data[i] != data[j]) return 0;
        int x = rank[i], y = rank[j];
        return rmq.query(min(x, y) + 1, max(x, y));
    }

    int compare(int l1, int r1, int l2, int r2) const {
        int a = r1 - l1, b = r2 - l2;
        if (min(a, b) && data[l1] != data[l2])
            return (unsigned char)data[l1] < (unsigned char)data[l2] ? -1 : 1;
        if (lcp(l1, l2) >= min(a, b)) return (a > b) - (a < b);
        return rank[l1] < rank[l2] ? -1 : 1;
    }
};

signed main() {
    SuffixLcp a("banana");
    cout << a.lcp(1, 3);
}
```

<a id="a150"></a>

### 04.19　SA-IS 诱导排序

[`string/sais.hpp`](algo/string/sais.hpp) · 63 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　线性时间构建字节串后缀序。
- **复杂度**　时间和空间 O(n+256)。
- **限制**　全字节可用，最后一个字符视作 L 型，结果不含空后缀。
- **接口**　sais(s) 返回从 0 开始的后缀起点排列。可交给 kasai 或 SuffixArray(s,order)。
- **思路**　LMS 按位置降序收集，首次按升序从桶尾写。诱导后同首字节的 LMS 若仍按位置降序即可停。否则借 sa 命名，重名才递归，再诱导。
- **推导**　LMS 是左邻为 L 的 S 位。若首轮 LMS 在同首字符桶内仍按位置降序，诱导前后的种子次序相同。此时 L 位按右邻的最终次序入桶，逆扫 S 位也一样。相同首字符下 L 先于 S，逐位右移便得整个后缀序。仅凭 LMS 名字互异不能跳过第二次诱导。
- **测试**　[string_suffix](tests/string_suffix.cpp)

```cpp
vector<int> sais_order(const auto& s, int sigma) {
    int n = s.size();
    if (!n) return {};
    vector<int> sa(n), b(sigma + 1), v;
    vector<char> t(n);
    v.reserve(n / 2);
    for (int i = n - 2; i >= 0; --i) {
        t[i] = s[i] == s[i + 1] ? t[i + 1] : s[i] < s[i + 1];
        if (!t[i] && t[i + 1]) {
            t[i + 1] = 2;
            v.push_back(i + 1);
        }
    }
    for (int x : s) ++b[x + 1];
    partial_sum(b.begin(), b.end(), b.begin());
    auto induce = [&] {
        auto p = b;
        for (int x : views::reverse(v)) sa[--p[s[x] + 1]] = x;
        p = b;
        sa[p[s[n - 1]]++] = n - 1;
        for (int x : sa)
            if (x && !t[x - 1]) sa[p[s[x - 1]]++] = x - 1;
        p = b;
        for (int x : views::reverse(sa))
            if (x && t[x - 1]) sa[--p[s[x - 1] + 1]] = x - 1;
    };
    induce();
    int m = 0;
    for (int x : sa)
        if (t[x] == 2) v[m++] = x;
    if (ranges::is_sorted(v, {}, [&](int x) { return pair{s[x], -x}; })) return sa;
    auto same = [&](int a, int b) {
        if (s[a] != s[b]) return false;
        while (++a < n && ++b < n && s[a] == s[b] && t[a] == t[b])
            if (t[a] == 2) return true;
        return false;
    };
    int k = 0;
    for (int i = 0; i < m; ++i) {
        if (!i || !same(v[i - 1], v[i])) ++k;
        sa[v[i]] = k - 1;
    }
    if (k < m) {
        for (int i = 1, j = 0; i < n; ++i)
            if (t[i] == 2) {
                v[j] = sa[i];
                sa[j++] = i;
            }
        v = sais_order(v, k);
        for (int& x : v) x = sa[x];
    }
    fill(sa.begin(), sa.end(), 0);
    induce();
    return sa;
}

vector<int> sais(string_view s) {
    return sais_order(span((const unsigned char*)s.data(), s.size()), 256);
}

signed main() {
    auto order = sais("banana");
}
```

<a id="a151"></a>

### 04.20　最小循环表示

[`string/min_rotation.hpp`](algo/string/min_rotation.hpp) · 22 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求所有循环移位中字典序最小者的起点。
- **复杂度**　时间 O(n)，额外空间 O(1)。
- **限制**　按无符号字节序，空串返回 0，并列取最小下标。
- **接口**　min_rotation(s) 返回起点下标。
- **思路**　始终令 i&lt;j，j 前只有 i 未被排除。首次失配淘汰较大一侧及其后 k 个位置。只需将 j+k 绕回，i+k 到末尾便可返回 i。
- **推导**　若 i 的尾部已用完仍相等，再判 i 失败将排除全部剩余起点。j 之后任一旋转与左移 j−i 的旋转比较，结论也不能更小，并列向前推即可。
- **测试**　[string_prefix](tests/string_prefix.cpp) · [string_suffix](tests/string_suffix.cpp)

```cpp
int min_rotation(string_view s) {
    int n = s.size(), i = 0, j = 1;
    // j 前只有 i 未被排除。i 的尾部全部相等时，i 再败将排除全部起点。
    for (int k = 0; j < n && i + k < n;) {
        int t = j + k;
        unsigned char a = s[i + k], b = s[t < n ? t : t - n];
        if (a == b) {
            ++k;
            continue;
        }
        if (a > b)
            i = max(i + k + 1, j), j = i + 1;
        else
            j += k + 1;
        k = 0;
    }
    return i;
}

signed main() {
    cout << min_rotation("baba");
}
```

<a id="a152"></a>

### 04.21　后缀自动机与稀疏转移

[`string/suffix_automaton.hpp`](algo/string/suffix_automaton.hpp) · 118 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计不同子串、结束位置计数及最长匹配后缀，支持逐串构造。
- **复杂度**　共 S 状态、E 边、σ 种符号。逐串扩展 L 个字符，稠密版用时 O(26L)，空间 O(26S)，匹配 m 字符 O(m)。稀疏版依次为 O(L log(σ+2)+E)、O(S+E)、O(m log(σ+2))。统计 O(S)，distinct 为 O(1)。
- **限制**　根 0。go、extend 的 x 在稠密版为 0 至 25，在 SparseSam 为整数。insert、matches 收小写串，稀疏版收任意字节串。状态号不超 INT32_MAX，输出权在 int 内。任意旧点交替扩展不保证线性。
- **接口**　SuffixAutomaton(s) 或 SparseSam。insert(s) 从根另插一串。extend(p,x,w=1) 对状态 p 的最长串追加符号 x。go(p,x) 缺边返回 0。distinct() 计不同子串，occurrences() 统计各状态权和，matches(t) 返回各位置的 (状态,长度)。
- **思路**　补边与分裂都改写连续一段同目标转移。独子内联，第二个孩子出现才分配行。分裂保留区间总长。计数时等子树贡献到齐再沿后缀链接上传。
- **推导**　非根状态负责的长度为 link 的最长长度加一到当前最长长度。分裂只把区间切为两段，总数不变。统计时每点等自身和每个孩子各一次，到访前剩余度数为零才往上走。
- **测试**　[string_sam](tests/string_sam.cpp)

```cpp
// 稠密版存小写字母编号，稀疏版存整数。
template <bool Sparse> struct BasicSam {
    struct State {
        int32_t len = 0, link = -1;
        int ends = 0;
        int32_t to = 0; // 独子直接存，分叉后存转移行的相反数。
        conditional_t<Sparse, int, int32_t> c = 0;
    };
    vector<State> st{{}};
    int total = 0;
    vector<conditional_t<Sparse, map<int, int32_t>, array<int32_t, 26>>> row{{}};

    explicit BasicSam(string_view s = {}) {
        st.reserve(2 * s.size() + 1);
        row.reserve(s.size());
        insert(s);
    }

    static int symbol(char c) { return Sparse ? (unsigned char)c : c - 'a'; }

    int go(int p, int x) const {
        assert(Sparse || (0 <= x && x < 26));
        const auto& a = st[p];
        if (a.to >= 0) return a.c == x ? a.to : 0;
        const auto& t = row[-a.to];
        if constexpr (Sparse) {
            auto it = t.find(x);
            return it == t.end() ? 0 : it->second;
        } else
            return t[x];
    }

    // q 为零时补边，否则分裂。递归时已遇到旧边，只会再分裂一次。
    int extend(int p, int x, int w = 1) {
        int q = go(p, x), len = st[p].len + 1LL;
        if (q && st[q].len == len) {
            st[q].ends += (u64)w;
            return q;
        }
        int u = st.size();
        if (u > INT32_MAX) throw length_error("BasicSam");
        st.push_back(q ? st[q] : State{});
        auto& a = st.back();
        a.len = len;
        a.ends = w;
        if (q) st[q].link = u;
        if (a.to < 0) {
            row.push_back(row[-a.to]);
            a.to = 1 - ssize(row);
        }
        do {
            auto& t = st[p];
            if (t.to > 0 && !q) {
                row.emplace_back();
                row.back()[t.c] = t.to;
                t.to = 1 - ssize(row);
            }
            if (t.to < 0)
                row[-t.to][x] = u;
            else
                t.c = x, t.to = u;
            p = t.link;
        } while (p >= 0 && go(p, x) == q);
        if (!q) {
            int v = p < 0 ? 0 : extend(p, x, 0);
            st[u].link = v;
            total += len - st[v].len;
        }
        return u;
    }

    int insert(string_view s) {
        int p = 0;
        for (char c : s) p = extend(p, symbol(c));
        return p;
    }

    // 每点等自己的贡献与所有儿子到齐，最后一次到访负责继续上传。
    vector<int> occurrences() const {
        int n = st.size();
        vector<int> cnt(n);
        vector<int32_t> deg(n);
        for (int i = 1; i < n; ++i) ++deg[st[i].link];
        for (int i = n - 1; i; --i) {
            cnt[i] += (u64)st[i].ends;
            for (int u = i; u && !deg[u]--; u = st[u].link)
                cnt[st[u].link] += (u64)cnt[u];
        }
        return cnt;
    }

    i128 distinct() const { return total; }

    vector<array<int, 2>> matches(string_view s) const {
        vector<array<int, 2>> ans;
        ans.reserve(s.size());
        int p = 0, len = 0;
        for (char c : s) {
            int x = symbol(c), q;
            while (!(q = go(p, x)) && p) {
                p = st[p].link;
                len = st[p].len;
            }
            len = q ? len + 1 : 0;
            p = q;
            ans.push_back({p, len});
        }
        return ans;
    }
};

using SuffixAutomaton = BasicSam<false>;
using SparseSam = BasicSam<true>;

signed main() {
    SuffixAutomaton sam("aba");
    auto match = sam.matches("baca");
}
```

<a id="a153"></a>

### 04.22　离线广义后缀自动机

[`string/generalized_sam.hpp`](algo/string/generalized_sam.hpp) · 195 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计多串的子串并集与总出现次数，复用相同前缀。
- **复杂度**　总词长 L，Trie 有 V 点。转换时间 O(26V+L)，空间 O(26V)。建 Trie 另计 O(26V+L+词数)。
- **限制**　小写字母，转移编号 0 至 25。状态号不超 INT32_MAX，输出权在 int 内。Trie 按经过次数或权重计贡献。空词不贡献非空串，零权分支保留。
- **接口**　generalized_sam(trie) 返回 SuffixAutomaton。
- **思路**　仅根和分叉排队。每条独子路径连续扩展，整段的补边与改向费用可向段尾深度收费。
- **推导**　普通层序可能反复改向。压链后每个非根分叉都能分到一个互不重复的后代叶，故所有段尾深度和至多是总词长的两倍。
- **测试**　[string_sam](tests/string_sam.cpp)

```cpp
// 稠密版存小写字母编号，稀疏版存整数。
template <bool Sparse> struct BasicSam {
    struct State {
        int32_t len = 0, link = -1;
        int ends = 0;
        int32_t to = 0; // 独子直接存，分叉后存转移行的相反数。
        conditional_t<Sparse, int, int32_t> c = 0;
    };
    vector<State> st{{}};
    int total = 0;
    vector<conditional_t<Sparse, map<int, int32_t>, array<int32_t, 26>>> row{{}};

    explicit BasicSam(string_view s = {}) {
        st.reserve(2 * s.size() + 1);
        row.reserve(s.size());
        insert(s);
    }

    static int symbol(char c) { return Sparse ? (unsigned char)c : c - 'a'; }

    int go(int p, int x) const {
        assert(Sparse || (0 <= x && x < 26));
        const auto& a = st[p];
        if (a.to >= 0) return a.c == x ? a.to : 0;
        const auto& t = row[-a.to];
        if constexpr (Sparse) {
            auto it = t.find(x);
            return it == t.end() ? 0 : it->second;
        } else
            return t[x];
    }

    // q 为零时补边，否则分裂。递归时已遇到旧边，只会再分裂一次。
    int extend(int p, int x, int w = 1) {
        int q = go(p, x), len = st[p].len + 1LL;
        if (q && st[q].len == len) {
            st[q].ends += (u64)w;
            return q;
        }
        int u = st.size();
        if (u > INT32_MAX) throw length_error("BasicSam");
        st.push_back(q ? st[q] : State{});
        auto& a = st.back();
        a.len = len;
        a.ends = w;
        if (q) st[q].link = u;
        if (a.to < 0) {
            row.push_back(row[-a.to]);
            a.to = 1 - ssize(row);
        }
        do {
            auto& t = st[p];
            if (t.to > 0 && !q) {
                row.emplace_back();
                row.back()[t.c] = t.to;
                t.to = 1 - ssize(row);
            }
            if (t.to < 0)
                row[-t.to][x] = u;
            else
                t.c = x, t.to = u;
            p = t.link;
        } while (p >= 0 && go(p, x) == q);
        if (!q) {
            int v = p < 0 ? 0 : extend(p, x, 0);
            st[u].link = v;
            total += len - st[v].len;
        }
        return u;
    }

    int insert(string_view s) {
        int p = 0;
        for (char c : s) p = extend(p, symbol(c));
        return p;
    }

    // 每点等自己的贡献与所有儿子到齐，最后一次到访负责继续上传。
    vector<int> occurrences() const {
        int n = st.size();
        vector<int> cnt(n);
        vector<int32_t> deg(n);
        for (int i = 1; i < n; ++i) ++deg[st[i].link];
        for (int i = n - 1; i; --i) {
            cnt[i] += (u64)st[i].ends;
            for (int u = i; u && !deg[u]--; u = st[u].link)
                cnt[st[u].link] += (u64)cnt[u];
        }
        return cnt;
    }

    i128 distinct() const { return total; }

    vector<array<int, 2>> matches(string_view s) const {
        vector<array<int, 2>> ans;
        ans.reserve(s.size());
        int p = 0, len = 0;
        for (char c : s) {
            int x = symbol(c), q;
            while (!(q = go(p, x)) && p) {
                p = st[p].link;
                len = st[p].len;
            }
            len = q ? len + 1 : 0;
            p = q;
            ans.push_back({p, len});
        }
        return ans;
    }
};

using SuffixAutomaton = BasicSam<false>;
using SparseSam = BasicSam<true>;

struct Trie {
    struct Node {
        int32_t to = 0; // 正数为独子，负数为转移行的相反数。
        char c = 0;
        int terminal = 0, pass = 0;
    };
    vector<Node> tr{{}};
    vector<array<int32_t, 26>> row{{}};
    int step(int u, char c) const {
        assert('a' <= c && c <= 'z');
        auto& t = tr[u];
        return t.to < 0 ? row[-t.to][c - 'a'] : t.c == c ? t.to : 0;
    }
    int insert(string_view s, int w = 1) {
        int u = 0;
        tr[u].pass += w;
        for (char c : s) {
            int v = step(u, c);
            if (!v) {
                if (tr.size() > INT32_MAX) throw length_error("Trie");
                if (tr.size() == tr.capacity())
                    tr.reserve(tr.size() + max(s.size(), tr.size()));
                auto& t = tr[u];
                v = tr.size();
                if (t.to > 0) {
                    row.emplace_back();
                    row.back()[t.c - 'a'] = t.to;
                    t.to = 1 - ssize(row);
                }
                if (!t.to)
                    t.c = c, t.to = v;
                else
                    row[-t.to][c - 'a'] = v;
                tr.emplace_back();
            }
            tr[u = v].pass += w;
        }
        tr[u].terminal += w;
        return u;
    }
    int find(string_view s) const {
        int u = 0;
        for (char c : s)
            if (!(u = step(u, c))) return -1;
        return u;
    }
    int count(string_view s) const {
        int u = find(s);
        return u < 0 ? 0 : tr[u].terminal;
    }
};

// 只在分叉时入队。中间的独子路径按一个串连续扩展。
inline SuffixAutomaton generalized_sam(const Trie& trie) {
    SuffixAutomaton sam;
    sam.st.reserve(2 * trie.tr.size());
    sam.row.reserve(trie.tr.size());
    vector<array<int32_t, 2>> q{{0, 0}};
    q.reserve(trie.row.size());
    for (int i = 0; i < ssize(q); ++i) {
        auto [u, p] = q[i];
        for (int x = 0; x < 26; ++x) {
            int s = p, y = x;
            for (int v = trie.step(u, 'a' + x); v > 0;) {
                auto& t = trie.tr[v];
                s = sam.extend(s, y, t.pass);
                if (t.to < 0) q.push_back({(int32_t)v, (int32_t)s});
                y = t.c - 'a';
                v = t.to;
            }
        }
    }
    return sam;
}

signed main() {
    Trie t;
    t.insert("ab");
    t.insert("ba");
    auto sam = generalized_sam(t);
}
```

<a id="a154"></a>

### 04.23　SAM 结束位置与文档区间索引

[`string/sam_endpos.hpp`](algo/string/sam_endpos.hpp) · 222 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　查询文档区间内的子串众数，或子串在目标区间内可匹配的最长前缀。
- **复杂度**　建图总长 L，标签数 m，文本长 n。构建 O(n+m+26L+L log(m+1))，空间 O(1+n+26L+L log(m+1))，区间查询 O(1+log(L+1)+log(m+1))，最长前缀 O(1+log²(n+1))。
- **限制**　小写字母。子串从 0 起、左闭右开，标签从 1 起、闭区间。m、L、状态编号和频数树编号不超过 INT32_MAX。
- **接口**　SamEndpos(text,words) 标签为文档号，SamEndpos(text) 标签为结束下标加一。query(l,r,i,j) 对非空 [i,j) 返回总数、最高频次、最小众数，无解全 0。单串 longest_prefix(a,b,c,d) 在 [a,b) 内匹配 [c,d) 的最长前缀。
- **思路**　倒读文档，按相邻标签的最高异位建树。单次出现直接用负标签，分叉只保存胜出叶号。沿后缀链接合并，单串用起点查终点，每个状态只记一个跨级祖先。
- **推导**　直接标签先串成链，轮到该状态才开真实节点，合并只改写本轮同层左根。单串内部按起点加一存储，返回时加上子串长度减一，得到最早结束标签。最长前缀可能停在一个状态的长度区间内部，须将能放下的部分与父亲的最长长度取大。
- **测试**　[string_sam](tests/string_sam.cpp)
- **整题**　[string_documents](examples/string_documents.cpp) · [string_positions](examples/string_positions.cpp)

```cpp
struct SamEndpos {
    using I = int32_t;
    struct State {
        I len = 0, link = -1, root = 0, jump = 0;
    };
    struct Node {
        array<I, 2> ch{};
        I data = 0, win = 0;
        int cnt() const { return data < 0 ? ~data : data >> 5; }
    };
    vector<State> st{{}};
    vector<array<I, 2>> match;
    vector<Node> tr{{}};
    int m;
    bool positions;

    I node(Node t) {
        if (tr.size() > INT32_MAX) throw length_error("SamEndpos");
        tr.push_back(t);
        return tr.size() - 1;
    }

    // 负下标 -i 是只有一次的标签 i。大计数另按位取反存，分叉层由孩子恢复。
    I mark(int n, int k = 0) const { return n < (1LL << 26) ? 32 * n + k : ~n; }
    I cnt(I p) const { return p < 0 ? 1 : tr[p].cnt(); }
    I win(I p) const { return p > 0 && tr[p].ch[0] ? tr[p].win : p; }
    I id(I w) const { return w < 0 ? -w : tr[w].win; }
    I better(I x, I y) const { return cnt(x) >= cnt(y) ? x : y; }
    I height(I p) const {
        if (p <= 0) return 0;
        if (tr[p].data >= 0) return tr[p].data & 31;
        auto [l, r] = tr[p].ch;
        return bit_width(unsigned(id(win(l)) ^ id(win(r))));
    }
    I merge(I a, I b, int first) {
        if (!a || !b) return a | b;
        I x = id(win(a)), y = id(win(b)), n = cnt(a) + cnt(b),
          k = bit_width(unsigned(x ^ y));
        I l = height(a), r = height(b);
        k = max({k, l, r});
        Node z{{}, mark(n, k), x};
        if (k) {
            auto side = [&](I p, I i, I h) {
                if (h == k) return tr[p].ch;
                array<I, 2> c{};
                c[i >> (k - 1) & 1] = p;
                return c;
            };
            auto u = side(a, x, l), v = side(b, y, r);
            I p = merge(u[0], v[0], first), q = merge(u[1], v[1], first);
            z.ch = {p, q};
            z.win = better(win(p), win(q));
        }
        // 只能覆盖本轮新建且已在目标层的左根，否则会破坏旧版本或形成自环。
        if (a >= first && l == k) return tr[a] = z, a;
        return node(z);
    }

    explicit SamEndpos(string_view s) : SamEndpos(s, {}, true) {}
    SamEndpos(string_view s, const vector<string>& words, bool pos = false)
        : m(pos ? s.size() : words.size()), positions(pos) {
        int n = positions ? m : 0, docs = n;
        if (!positions)
            for (auto& w : words) n += w.size(), docs += !w.empty();
        if (max(n, m) > INT32_MAX) throw length_error("SamEndpos");
        if (!n || (positions && s.find_first_not_of(s[0]) == s.npos)) return;
        match.resize(s.size());
        int width = bit_width((u64)m);
        vector<array<I, 2>> tag(1);
        if (!positions) tag.reserve(1 + n);
        // 每个非空标签前缀都会少一次合并，按相邻标签的最高异位扣减。
        int bound = 1 + n * (width + 1), last[26]{};
        vector<array<I, 26>> go(1);
        int cap = positions ? 2 * n + 1 : 2 * (n - docs) + min(docs, 26LL) + 1;
        cap = min(cap, 1LL + INT32_MAX);
        go.reserve(cap);
        st.reserve(cap);
        auto extend = [&](auto&& self, int p, int x) -> I {
            if (p < 0) return 0;
            I q = go[p][x], len = st[p].len + 1;
            if (q && st[q].len == len) return q;
            if (st.size() > INT32_MAX) throw length_error("SamEndpos");
            I u = st.size();
            st.push_back({len, st[q].link});
            go.push_back(q ? go[q] : array<I, 26>{});
            if (q) st[q].link = u;
            do {
                go[p][x] = u;
                p = st[p].link;
            } while (p >= 0 && go[p][x] == q);
            if (!q) st[u].link = self(self, p, x);
            return u;
        };
        // 全部倒读。单串贴原串起点，多串贴文档号，文本最后只匹配。
        for (int t = positions ? 0 : m; t >= 0; --t) {
            string_view w = t ? string_view(words[t - 1]) : s;
            I p = 0, len = 0;
            for (int j = ssize(w); j--;) {
                int x = w[j] - 'a';
                assert(0 <= x && x < 26);
                if (t || positions) {
                    int id = t ? t : j + 1, prev = exchange(last[x], id);
                    bound -= prev ? bit_width((u64)(id ^ prev)) : width + 1;
                    p = extend(extend, p, x);
                    auto& r = st[p].root;
                    if (r) {
                        int z = r < 0 ? -r : tag[r][1];
                        bound -= width - bit_width(unsigned(id ^ z));
                        tag.push_back({r, I(id)});
                        r = ssize(tag) - 1;
                    } else
                        r = -id;
                    ++len;
                } else {
                    while (p && !go[p][x]) len = st[p = st[p].link].len;
                    p = go[p][x];
                    len = p ? len + 1 : 0;
                }
                if (!t) match[j] = {p, len};
            }
        }
        decltype(go)().swap(go);
        tr.reserve(min(bound, 1LL + INT32_MAX));
        // 直接标签链递增。先读完所有比 lim 更低的相邻分叉。
        auto head = [&](I v) { return v > 0 ? tag[v][1] : -v; };
        auto unpack = [&](auto&& self, I& p, I lim) -> I {
            I u = -head(p);
            while (p > 0) {
                I t = tag[p][0], k = bit_width(unsigned(tag[p][1] ^ head(t)));
                if (k >= lim) break;
                p = t;
                I v = self(self, p, k);
                u = node({{u, v}, mark(cnt(u) + cnt(v), k), win(u)});
            }
            return u;
        };
        // d 顺次存儿子数、下个兄弟、完成栈的前驱和深度。
        I top = 0;
        vector<I> d(st.size());
        for (int i = 1; i < ssize(st); ++i) ++d[st[i].link];
        for (int i = ssize(st) - 1; i; --i)
            for (int u = i; u && !d[u]--; u = st[u].link) {
                int p = st[u].link, first = tr.size();
                auto& r = st[u].root;
                if (r > 0) r = unpack(unpack, r, 32);
                for (int v = st[u].jump; v; v = exchange(d[v], exchange(top, v)))
                    r = merge(r, st[v].root, first);
                d[u] = exchange(p ? st[p].jump : top, u);
            }
        d[0] = 0;
        for (int u = top; u;) {
            int p = st[u].link, q = st[p].jump, r = st[q].jump;
            st[u].jump = d[p] - d[q] == d[q] - d[r] ? r : p;
            u = exchange(d[u], d[p] + 1);
        }
    }

    // 等长两跳与当前边合一，跳长只有 1,3,7,...。
    int climb(int u, auto ok) const {
        int v;
        while (ok(v = st[u].jump) || (v != st[u].link && ok(v = st[u].link))) u = v;
        return u;
    }
    template <bool first = false> int pick(int p, int l, int r, int& cnt) const {
        I u = win(p);
        int tag = id(u), w = height(p), x = tag >> w << w, y = x + (1LL << w) - 1;
        if (l > y || r < x) return 0;
        if (first && tag >= l) return u;
        if (l <= x && y <= r) {
            cnt += this->cnt(p);
            return u;
        }
        I a = pick<first>(tr[p].ch[0], l, r, cnt);
        if (first && a) return a;
        I b = pick<first>(tr[p].ch[1], l, r, cnt);
        return better(a, b);
    }
    array<int, 3> query(int l, int r, int i, int j) const {
        assert(0 <= i && i < j &&
               (positions ? j <= m : match.empty() || j <= ssize(match)));
        int k = j - i, shift = positions ? k - 1 : 0;
        l = max(l, shift + 1);
        r = min(r, m);
        if (l > r || (match.empty() && !positions)) return {};
        if (match.empty()) return {r - l + 1, 1, l};
        auto [u, n] = match[i];
        if (n < k) return {};
        u = climb(u, [&](int x) { return st[x].len >= k; });
        I v = st[u].root, tag = id(win(v));
        // 单串标签各异，个数恰等于最早到最晚可用起点之间的长度时没有空隙。
        if (positions && m + 2 - tag - cnt(v) == st[u].len) {
            int x = max(l, tag + shift), y = min(r, tag + shift + cnt(v) - 1);
            if (x > y) return {};
            return {y - x + 1, 1, x};
        }
        int z = 0, p = pick(st[u].root, l - shift, r - shift, z);
        return {z, cnt(p), p ? id(p) + shift : 0};
    }
    int longest_prefix(int a, int b, int c, int d) const {
        assert(positions);
        int k = min(b - a, d - c);
        if (!k || match.empty() || (a <= c && c + k <= b)) return k;
        auto cap = [&](int u) {
            I v = st[u].root, tag = id(win(v));
            if (m + 2 - tag - cnt(v) == st[u].len && a + st[u].len <= m)
                return b + 1 - max<int>(a + 1, tag);
            int z = 0, p = pick<true>(st[u].root, a + 1, m, z);
            return p ? b + 1 - id(p) : 0;
        };
        // 先看长度 k 所属状态，再找整段仍放不下的最高祖先。
        int u = climb(match[c][0], [&](int x) { return st[x].len >= k; });
        if (cap(u) >= k) return k;
        u = climb(u, [&](int x) { return st[x].len > cap(x); });
        return max<int>(st[st[u].link].len, cap(u));
    }
};

signed main() {
    SamEndpos t("ababa");
    assert(t.query(4, 5, 0, 3)[2] == 5);
    cout << t.longest_prefix(0, 3, 2, 5);
}
```

<a id="a155"></a>

### 04.24　Manacher 回文半径

[`string/manacher.hpp`](algo/string/manacher.hpp) · 19 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求所有奇偶回文半径，判断子串是否为回文。
- **复杂度**　预处理时间和空间 O(n)，查询 O(1)。
- **限制**　任意字节，不需要保留哨兵字符，空区间为回文。
- **接口**　Manacher(s) 的 len[l+r] 存与 [l,r) 同中心的最大回文长度。palindrome(l,r) 判回文。
- **思路**　用两倍中心下标兼容奇偶。镜像长度截到已知最右端，再按一对字符向外扩展。
- **推导**　奇中心 i 的含心半径为 (len[2i+1]+1)/2，i 左侧空隙的偶半径为 len[2i]/2。边界空隙也有槽位，空区间统一判真。
- **测试**　[string_matching](tests/string_matching.cpp)

```cpp
struct Manacher {
    // len[l+r] 是中心与 [l,r) 相同的最长回文长度。
    vector<int> len;
    explicit Manacher(string_view s) : len(2 * s.size() + 1) {
        int n = 2 * s.size();
        for (int i = 1, c = 0, r = 0; i < n; ++i) {
            int k = i < r ? min(len[2 * c - i], r - i) : i % 2;
            while (k < i && i + k < n && s[(i - k) / 2 - 1] == s[(i + k) / 2]) k += 2;
            len[i] = k;
            if (i + k > r) c = i, r = i + k;
        }
    }
    bool palindrome(int l, int r) const { return len[l + r] >= r - l; }
};

signed main() {
    Manacher t("abba");
    cout << t.palindrome(0, 4);
}
```

<a id="a156"></a>

### 04.25　回文自动机与撤销

[`string/palindrome_tree.hpp`](algo/string/palindrome_tree.hpp) · 92 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　逐字维护所有不同回文串、当前回文后缀个数和出现次数。
- **复杂度**　固定字母表，构建 O(n)，追加均摊 O(1)，撤销 O(1)，统计 O(n)，空间 O(26n)。
- **限制**　小写字母，状态编号不超过 INT32_MAX。根 0、1 长度为 0、−1。rollback 为 true 才能撤销。
- **接口**　PalindromeTree(s,rollback)，append(c) 返回 last，st[last].suffixes 计后缀数，go(u,c-'a') 查转移，occurrences() 求频数，pop() 撤销。
- **思路**　两根直接查表，其余用儿子链。按前导字符掩码和低位计数找可扩展的最长真后缀，单字符掩码直接用失配边。
- **推导**　设新回文最长真回文后缀为 q，前面是字符 y。y 的最优前驱正是 q，其他字符沿用 q 的表。每步最多新建一个回文。若撤销使最长后缀计数清零，此点恰为最后新建的点，直接摘链回收。
- **测试**　[string_palindrome](tests/string_palindrome.cpp)
- **整题**　[string_pal_suffix](examples/string_pal_suffix.cpp)

```cpp
struct PalindromeTree {
    struct Node {
        int len = 0, ends = 0, pos = 0;
        int32_t link = 1, suffixes = 0, head = 0, next = 0;
        unsigned mask = 0;
        char c = 0;
    };
    vector<Node> st = vector<Node>(2);
    vector<int32_t> history, quick;
    array<array<int32_t, 26>, 2> root{};
    string text;
    int last = 0;
    explicit PalindromeTree(string_view s = {}, bool rollback = false) {
        st[1].len = -1;
        st.reserve(s.size() * 2 + 2);
        if (rollback) {
            history.reserve(s.size() + 2);
            history.push_back(0);
        }
        for (char c : s) append(c);
    }
    int go(int p, int x) const {
        if (p < 2) return root[p][x];
        for (int u = st[p].head; u; u = st[u].next)
            if (st[u].c == 'a' + x) return u;
        return 0;
    }
    // 每个可能的前导字母只存一次，单字母直接指向失配后缀。
    int direct(int p, int x) const {
        auto& a = st[p];
        unsigned b = 1u << x;
        if (!(a.mask & b)) return 1;
        return a.mask == b ? a.link : quick[a.pos + popcount(a.mask & (b - 1))];
    }
    int extendible(int p, char c) const {
        int i = ssize(text) - 2 - st[p].len;
        return i >= 0 && text[i] == c ? p : direct(p, c - 'a');
    }
    int append(char c) {
        assert('a' <= c && c <= 'z');
        if (!history.empty()) history.push_back(last);
        text.push_back(c);
        int x = c - 'a', p = extendible(last, c), u = go(p, x);
        if (!u) {
            if (st.size() > INT32_MAX) throw length_error("PalindromeTree");
            int32_t q = p == 1 ? 0 : go(extendible(st[p].link, c), x);
            u = st.size();
            st.push_back({st[p].len + 2, 0, ssize(quick), q, st[q].suffixes + 1, 0,
                          st[p].head, 0, c});
            st[p].head = u;
            if (p < 2) root[p][x] = u;

            int y = text[ssize(text) - 1 - st[q].len] - 'a';
            st[u].mask = st[q].mask | (1u << y);
            if (!has_single_bit(st[u].mask))
                for (unsigned b = st[u].mask; b; b &= b - 1) {
                    int i = countr_zero(b);
                    quick.push_back(i == y ? q : direct(q, i));
                }
        }
        ++st[u].ends;
        return last = u;
    }
    bool pop() {
        if (history.size() < 2) return false;
        int u = exchange(last, history.back());
        history.pop_back();
        if (!--st[u].ends) {
            int p = extendible(last, text.back());
            st[p].head = st[u].next;
            if (p < 2) root[p][text.back() - 'a'] = 0;
            quick.resize(st[u].pos);
            st.pop_back();
        }
        text.pop_back();
        return true;
    }
    vector<int> occurrences() const {
        vector<int> cnt(st.size());
        for (int i = ssize(st) - 1; i >= 2; --i) {
            cnt[i] += st[i].ends;
            cnt[st[i].link] += cnt[i];
        }
        return cnt;
    }
};

signed main() {
    PalindromeTree t("aba", true);
    t.pop();
    cout << t.st[t.last].suffixes;
}
```

<a id="a157"></a>

### 04.26　最长双倍回文串

[`string/double_palindrome.hpp`](algo/string/double_palindrome.hpp) · 19 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求形如 PP 的最长子串，P 是非空偶回文串。
- **复杂度**　时间和空间 O(n)。
- **限制**　任意字节，P 的长度须为正偶数。
- **接口**　longest_double_palindrome(s) 返回长度，不存在则为 0。
- **思路**　只扩偶回文。新半径 k 为偶数时，检查左半中心的半径是否至少 k/2。旧右界内的解已在镜像位置出现。
- **推导**　外层回文的右半是左半的翻转。左半本身回文就等价于两半相同。整段若落在更早中心的右界内，镜像给出等长的更早答案，因此只检查实际成功扩展。
- **测试**　[string_palindrome](tests/string_palindrome.cpp)
- **整题**　[string_double](examples/string_double.cpp)

```cpp
// 只需偶回文。若未越过最右界，镜像处已有同一回文。
inline int longest_double_palindrome(string_view s) {
    int n = s.size(), best = 0;
    vector<int> a(n);
    for (int i = 1, c = 0, r = 0; i + best < n; ++i) {
        int k = i < r ? min(a[2 * c - i], r - i) : 0;
        while (i > k && i + k < n && s[i - k - 1] == s[i + k]) {
            ++k;
            if (!(k & 1) && a[i - k / 2] >= k / 2) best = max(best, k);
        }
        a[i] = k;
        if (i + k > r) c = i, r = i + k;
    }
    return 2 * best;
}

signed main() {
    cout << longest_double_palindrome("abbaabba");
}
```

<a id="a158"></a>

### 04.27　动态回文匹配总分

[`string/palindrome_score.hpp`](algo/string/palindrome_score.hpp) · 131 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计当前串与所有长度为 L 的目标串的相同非空回文子串位置对数。
- **复杂度**　q 次增删共 O(q+log(L+1))。最大文本长度 n，固定字母表下空间 O(n+1)。
- **限制**　模数正，0≤L≤LLONG_MAX，使用前 alphabet 个小写字母，1≤alphabet≤26。状态编号不超过 INT32_MAX。
- **接口**　PalindromeScore(L,mod,alphabet) 默认 26 个字符，append(c) 追加，pop() 撤销，total 为答案对 mod 的余数。
- **思路**　长 k≤L 的权为 (L−k+1) 乘字母表大小的 L−k 次幂，更长的权为零，沿失配链累加。只补用到的长度，递减指数时复用偶次幂。
- **推导**　权值按长度递增补齐，指数恰好逐次减一。算奇次幂时平方已得到下一次所需的偶次幂。每层只在第一次和奇数时递归，传到下一层的指数仍然连续递减。撤销保留权表。
- **测试**　[string_palindrome](tests/string_palindrome.cpp)
- **整题**　[string_score](examples/string_score.cpp)

```cpp
struct PalindromeTree {
    struct Node {
        int len = 0, ends = 0, pos = 0;
        int32_t link = 1, suffixes = 0, head = 0, next = 0;
        unsigned mask = 0;
        char c = 0;
    };
    vector<Node> st = vector<Node>(2);
    vector<int32_t> history, quick;
    array<array<int32_t, 26>, 2> root{};
    string text;
    int last = 0;
    explicit PalindromeTree(string_view s = {}, bool rollback = false) {
        st[1].len = -1;
        st.reserve(s.size() * 2 + 2);
        if (rollback) {
            history.reserve(s.size() + 2);
            history.push_back(0);
        }
        for (char c : s) append(c);
    }
    int go(int p, int x) const {
        if (p < 2) return root[p][x];
        for (int u = st[p].head; u; u = st[u].next)
            if (st[u].c == 'a' + x) return u;
        return 0;
    }
    // 每个可能的前导字母只存一次，单字母直接指向失配后缀。
    int direct(int p, int x) const {
        auto& a = st[p];
        unsigned b = 1u << x;
        if (!(a.mask & b)) return 1;
        return a.mask == b ? a.link : quick[a.pos + popcount(a.mask & (b - 1))];
    }
    int extendible(int p, char c) const {
        int i = ssize(text) - 2 - st[p].len;
        return i >= 0 && text[i] == c ? p : direct(p, c - 'a');
    }
    int append(char c) {
        assert('a' <= c && c <= 'z');
        if (!history.empty()) history.push_back(last);
        text.push_back(c);
        int x = c - 'a', p = extendible(last, c), u = go(p, x);
        if (!u) {
            if (st.size() > INT32_MAX) throw length_error("PalindromeTree");
            int32_t q = p == 1 ? 0 : go(extendible(st[p].link, c), x);
            u = st.size();
            st.push_back({st[p].len + 2, 0, ssize(quick), q, st[q].suffixes + 1, 0,
                          st[p].head, 0, c});
            st[p].head = u;
            if (p < 2) root[p][x] = u;

            int y = text[ssize(text) - 1 - st[q].len] - 'a';
            st[u].mask = st[q].mask | (1u << y);
            if (!has_single_bit(st[u].mask))
                for (unsigned b = st[u].mask; b; b &= b - 1) {
                    int i = countr_zero(b);
                    quick.push_back(i == y ? q : direct(q, i));
                }
        }
        ++st[u].ends;
        return last = u;
    }
    bool pop() {
        if (history.size() < 2) return false;
        int u = exchange(last, history.back());
        history.pop_back();
        if (!--st[u].ends) {
            int p = extendible(last, text.back());
            st[p].head = st[u].next;
            if (p < 2) root[p][text.back() - 'a'] = 0;
            quick.resize(st[u].pos);
            st.pop_back();
        }
        text.pop_back();
        return true;
    }
    vector<int> occurrences() const {
        vector<int> cnt(st.size());
        for (int i = ssize(st) - 1; i >= 2; --i) {
            cnt[i] += st[i].ends;
            cnt[st[i].link] += cnt[i];
        }
        return cnt;
    }
};

struct PalindromeScore {
    PalindromeTree tree{"", true};
    int limit, mod, base, total = 0;
    vector<int> weight, score{0, 0}, even;
    PalindromeScore(int length, int modulus, int alphabet = 26)
        : limit(length), mod(modulus), base(alphabet), even(63, -1) {
        assert(limit >= 0 && mod > 0 && 1 <= base && base <= 26);
    }
    // 指数逐次递减。奇数次幂会算出下次需要的偶数次幂。
    int power(int e, int i = 0) {
        if (!e) return 1;
        if (!(e & 1) && even[i] >= 0) return even[i];
        int p = power(e / 2, i + 1);
        even[i] = (i128)p * p % mod;
        return e & 1 ? (i128)even[i] * base % mod : even[i];
    }
    int add(int a, int b) const { return a >= mod - b ? a - (mod - b) : a + b; }
    void append(char c) {
        int p = tree.append(c);
        if (p == ssize(score)) {
            int k = tree.st[p].len;
            while (ssize(weight) < min(k, limit)) {
                int d = limit - ssize(weight);
                weight.push_back((i128)d * power(d - 1) % mod);
            }
            score.push_back(add(score[tree.st[p].link], k > limit ? 0 : weight[k - 1]));
        }
        total = add(total, score[p]);
    }
    bool pop() {
        if (!tree.last) return false;
        total -= score[tree.last];
        if (total < 0) total += mod;
        tree.pop();
        score.resize(tree.st.size());
        return true;
    }
};

signed main() {
    PalindromeScore t(2, 1000000007);
    t.append('a');
    cout << t.total;
}
```

<a id="a159"></a>

### 04.28　位集优化动态匹配

[`string/bitset_matcher.hpp`](algo/string/bitset_matcher.hpp) · 86 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　单点改字符、统计区间匹配次数及覆盖 k 次匹配的最短子串。
- **复杂度**　建表时间与空间 O(n)，修改 O(1)，计数最坏 O(r−l+1)，最短覆盖最坏 O(n+1)，临时空间 O(m+max(0,k)+1)。
- **限制**　小写字母，模式长 m，区间 [l,r)，允许重叠。空模式计 r−l+1 次，1≤k≤n+1 时最短覆盖为 k−1。k≤0 总返回 0。
- **接口**　BitsetMatcher(s)，set(i,c)，count(l,r,t)，shortest(k,t) 无解返回 -1。
- **思路**　按字对齐，先试前两位和上次排除整块的偏移。两字拼成 u128 右移取 64 个起点。比较数超预算后，从下一个字首开始跑 KMP。
- **推导**　访问顺序按起点递增。本字内的起点都在本轮完整验证，即使匹配要跨字。至多超支一个模式长度就切到线性匹配，空模式不消耗预算。滚动记录最近 k 次，起点差为 k−1 时已经最短。
- **测试**　[string_matching](tests/string_matching.cpp)
- **整题**　[string_bitset](examples/string_bitset.cpp) · [string_shortest](examples/string_shortest.cpp)

```cpp
struct BitsetMatcher {
    string text;
    array<vector<u64>, 26> m;
    static int symbol(char c) {
        assert('a' <= c && c <= 'z');
        return c - 'a';
    }
    explicit BitsetMatcher(string_view s) : text(s) {
        for (auto& a : m) a.resize(s.size() / 64 + 2);
        for (int i = 0; i < ssize(s); ++i) m[symbol(s[i])][i / 64] |= 1ULL << (i % 64);
    }
    void set(int i, char c) {
        assert(0 <= i && i < ssize(text));
        u64 b = 1ULL << (i % 64);
        m[symbol(exchange(text[i], c))][i / 64] ^= b;
        m[symbol(c)][i / 64] ^= b;
    }
    void blocks(int l, int r, string_view p, auto visit) const {
        assert(0 <= l && l <= r && r <= ssize(text));
        int last = r - ssize(p), pivot = ssize(p) - 1, budget = (r - l) / 2;
        for (int i = l / 64 * 64; i <= last; i += 64) {
            // 旧块内的起点均已完整检查，从下一个块重新跑 KMP。
            if (budget < 0) {
                vector<int> f(p.size() + 1);
                auto advance = [&](int j, char c) {
                    while (j && p[j] != c) j = f[j];
                    return j + (p[j] == c);
                };
                for (int j = 1; j < ssize(p); ++j) f[j + 1] = advance(f[j], p[j]);
                for (int j = 0; i < r; ++i)
                    if ((j = advance(j, text[i])) == ssize(p)) {
                        if (visit(i + 1 - j, 1)) break;
                        j = f[j];
                    }
                return;
            }
            int j = 0, k = i / 64;
            u64 b = p.empty() ? ~0ULL : m[symbol(p[j++])][k];
            if (j < ssize(p)) {
                auto& a = m[symbol(p[j++])];
                b &= (a[k] >> 1 | a[k + 1] << 63);
            }
            if (i < l) b &= ~0ULL << (l - i);
            if (i + 63 > last) b &= ~0ULL >> (i + 63 - last);
            // 留住使整块落空的偏移，下个块检查完头两个字母后先试它。
            for (; b && j < ssize(p); ++j) {
                auto& a = m[symbol(p[pivot])];
                int q = k + pivot / 64;
                b &= ((u128)a[q + 1] << 64 | a[q]) >> (pivot % 64);
                if (b && ++pivot >= ssize(p)) pivot = 2;
            }
            budget -= j;
            if (b && visit(i, b)) break;
        }
    }
    int count(int l, int r, string_view p) const {
        int ans = 0;
        blocks(l, r, p, [&](int, u64 b) {
            ans += popcount(b);
            return false;
        });
        return ans;
    }
    int shortest(int k, string_view p) const {
        if (k <= 0) return 0;
        if (k > ssize(text) - ssize(p) + 1) return -1;
        vector<int> a(k);
        int h = 0, n = 0, best = LLONG_MAX;
        blocks(0, text.size(), p, [&](int i, u64 b) {
            for (; b; b &= b - 1) {
                int x = i + countr_zero(b);
                a[h++] = x;
                if (h == k) h = 0;
                if (++n >= k) best = min(best, x - a[h]);
                if (best == k - 1) return true;
            }
            return false;
        });
        return best == LLONG_MAX ? -1 : best + ssize(p);
    }
};

signed main() {
    BitsetMatcher m("aaaa");
    cout << m.shortest(2, "aa");
}
```

<a id="a160"></a>

### 04.29　在线 Border 起点权和

[`string/border_series.hpp`](algo/string/border_series.hpp) · 35 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　追加整数符号并统计所有非空 border 作为后缀的起点权值和。
- **复杂度**　连续追加 n 项总时间与空间 O(n)，单步最坏 O(n)。
- **限制**　包含整串，支持负权。符号与权值均为有符号 64 位，长度不超过 INT32_MAX。
- **接口**　BorderSeries b，b.append(symbol,value) 返回当前所有匹配起点的权值和，类型 i128。
- **思路**　追加新起点，失配时永久删除一个起点。匹配时按优化失配指针跳过后继相同的一段，跳到的位置必失配或结束。
- **推导**　旧整串总能延长。其他候选由最长真 border 沿失配链走到空串，空串对应新起点。匹配时同后继的整段都保留。失配必须逐个减权，不能用同样的跳法，比如 aab。
- **测试**　[string_matching](tests/string_matching.cpp)
- **整题**　[string_borders](examples/string_borders.cpp)

```cpp
struct BorderSeries {
    struct Item {
        int x, w;
        int32_t fail, jump;
    };
    vector<Item> s;
    int longest = -1;
    i128 sum = 0;
    i128 append(int x, int w) {
        if (s.size() >= INT32_MAX) throw length_error("BorderSeries");
        int n = s.size();
        int32_t p = exchange(longest, 0);
        s.push_back({x, w, p, p >= 0 && s[p].x == x ? s[p].jump : p});
        sum += w;
        // 成功时跳过所有同后继的 border。一次失败永久删除一个起点。
        while (p >= 0) {
            auto& a = s[p];
            if (a.x == x) {
                longest = max<int>(longest, p + 1);
                p = a.jump;
            } else {
                sum -= s[n - p].w;
                p = a.fail;
            }
        }
        return sum;
    }
};

signed main() {
    BorderSeries b;
    b.append(1, 2);
    auto total = b.append(1, 3);
    assert(total == 5);
}
```

<a id="a161"></a>

### 04.30　回文等差分组与划分 DP

[`string/palindrome_series.hpp`](algo/string/palindrome_series.hpp) · 45 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计把字符串切分为非空偶回文段的方案数。
- **复杂度**　时间 O(n log(n+1))，空间 O(n)。
- **限制**　任意字节，模数为正，长度不超过 INT32_MAX。奇数长返回 0，空串的一个空划分也要取模。
- **接口**　even_palindrome_partitions(s,mod) 返回方案数取模。
- **思路**　按字对计算长度。两个单调指针从偶回文半径中取最长和次长后缀，继承旧等差组。按左端点复用上一项的组和。
- **推导**　长度 p、q 为最长和次长偶回文后缀的半长，d=p−q。长度 q 的回文也是长度 p 的前缀，因此它在 i−d 处出现过。跳过旧分组中更长的部分，若组内差也为 d 就合并。
- **测试**　[string_palindrome](tests/string_palindrome.cpp)
- **整题**　[string_partitions](examples/string_partitions.cpp)

```cpp
inline int even_palindrome_partitions(string_view s, int mod) {
    assert(mod > 0);
    int n = s.size();
    if (n % 2 || mod == 1) return 0;
    if (n > INT32_MAX) throw length_error("even_palindrome_partitions");
    vector<int32_t> a(n + 1);
    for (int i = 1, c = 0, r = 0; i < n; ++i) {
        int k = i < r ? min<int>(a[2 * c - i], r - i) : 0;
        while (k < i && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        a[i] = k;
        if (i + k > r) c = i, r = i + k;
    }
    struct Group {
        int32_t d, len, next;
    };
    vector<Group> t(n / 2 + 1);
    vector<int> dp(n / 2 + 1), sum(n / 2 + 1);
    dp[0] = 1;
    auto add = [&](int x, int y) { return x >= mod - y ? x - (mod - y) : x + y; };
    for (int i = 1, x = 0, y = 0; i <= n / 2; ++i) {
        // 最早的两个未过期中心给出最长和次长偶回文，长度以字对计。
        while (x + a[x] < 2 * i) ++x;
        if (x == 2 * i) continue;
        y = max(y, x + 1);
        while (y + a[y] < 2 * i) ++y;
        int p = 2 * i - x, q = 2 * i - y, d = y - x, v = i - d;
        // 次长后缀同时是前缀，从它第一次结束的位置继承分组。
        while (q && t[v].len >= q) v = t[v].next;
        t[i] = q && t[v].d == d ? t[v] : Group{(int32_t)d, (int32_t)q, (int32_t)v};
        for (int u = i; p;) {
            auto [h, l, w] = t[u];
            int& z = sum[i - p];
            // 同一起点的前一回文恰为本回文的最长真回文前缀。
            z = add(dp[i - l - h], p > l + h ? z : 0);
            dp[i] = add(dp[i], z);
            u = w;
            p = l;
        }
    }
    return dp.back();
}

signed main() {
    cout << even_palindrome_partitions("aaaa", 1000000007);
}
```

<a id="dp"></a>

## 动态规划

<a id="a162"></a>

### 05.01　背包松弛与不可达状态

[`dp/knapsack_relax.hpp`](algo/dp/knapsack_relax.hpp) · 14 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　用旧状态加收益更新最大值，不让无效候选溢出。
- **复杂度**　时间和空间 O(1)。
- **限制**　LLONG_MIN 专作不可达标记。有限状态要高于它，收益可用 i128。
- **接口**　knapsack_relax(best,prev,value) 原地更新 best，正溢出抛 overflow_error。
- **思路**　先跳过不可达状态，用编译器内建加法判断结果是否落在目标类型内。过低的候选不可能改善。
- **测试**　[dp](tests/dp.cpp)

```cpp
inline void knapsack_relax(int& best, int prev, auto value) {
    int x;
    if (prev == LLONG_MIN) return;
    if (!__builtin_add_overflow(prev, value, &x))
        best = max(best, x);
    else if (value > 0)
        throw overflow_error("knapsack value");
}

signed main() {
    int x = LLONG_MIN;
    knapsack_relax(x, 4, 5);
    assert(x == 9);
}
```

<a id="a163"></a>

### 05.02　01 与完全背包

[`dp/knapsack.hpp`](algo/dp/knapsack.hpp) · 24 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　同一容量数组加入一件或不限次数的物品。
- **复杂度**　容量 C，单种物品时间 O(C+1)，额外空间 O(1)。
- **限制**　01 体积非负，完全体积为正。所有需要保留的状态在 int 内且高于 LLONG_MIN。
- **接口**　knapsack_01(dp,v,w) 倒序，收益 w 为 i128。knapsack_unbounded(dp,v,w) 正序，收益为 int。原地更新 dp[0..C]。
- **思路**　不要求装满时全置零。恰好装满只让 dp[0] 为零，其他为 LLONG_MIN。倒序读旧层，正序可重复读新层。
- **推导**　两种循环只差方向。若把 01 改成正序，容量 2、物品体积和价值都为 1 时会错误地拿到 2。
- **测试**　[dp](tests/dp.cpp)

```cpp
inline void knapsack_relax(int& best, int prev, auto value) {
    int x;
    if (prev == LLONG_MIN) return;
    if (!__builtin_add_overflow(prev, value, &x))
        best = max(best, x);
    else if (value > 0)
        throw overflow_error("knapsack value");
}

inline void knapsack_01(vector<int>& dp, int v, i128 w) {
    assert(v >= 0);
    for (int j = ssize(dp) - 1; j >= v; --j) knapsack_relax(dp[j], dp[j - v], w);
}
inline void knapsack_unbounded(vector<int>& dp, int v, int w) {
    assert(v > 0);
    for (int j = v; j < ssize(dp); ++j) knapsack_relax(dp[j], dp[j - v], w);
}

signed main() {
    vector<int> f(9);
    knapsack_01(f, 2, 3);
    knapsack_unbounded(f, 3, 4);
    assert(f[8] == 11);
}
```

<a id="a164"></a>

### 05.03　常数空间多重背包

[`dp/knapsack_bounded.hpp`](algo/dp/knapsack_bounded.hpp) · 48 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　同一物品最多加入 count 件，兼容恰好装满。
- **复杂度**　容量 C，时间 O(C+1)，额外空间 O(1)。
- **限制**　体积 v 为正，数量非负。数组非空，有限最优状态在 int 内且高于 LLONG_MIN。
- **接口**　knapsack_bounded(dp,v,w,count) 原地更新 dp[0..C]。
- **思路**　从右向左每块取 (count+1)v 个容量。同块正扫得到起点在本块的最大值，跨块倒扫前块未改的旧行，每退一格已有候选减 w。
- **推导**　最后一项在同块内已见齐所有合法起点。其余项从大到小递推，每退一件少付 w，前一块多出一个恰好取满的起点。负价值时跨块临时值可能很小，仍需保留到下一步。
- **测试**　[dp](tests/dp.cpp)

```cpp
inline void knapsack_relax(int& best, int prev, auto value) {
    int x;
    if (prev == LLONG_MIN) return;
    if (!__builtin_add_overflow(prev, value, &x))
        best = max(best, x);
    else if (value > 0)
        throw overflow_error("knapsack value");
}

inline void knapsack_01(vector<int>& dp, int v, i128 w) {
    assert(v >= 0);
    for (int j = ssize(dp) - 1; j >= v; --j) knapsack_relax(dp[j], dp[j - v], w);
}
inline void knapsack_unbounded(vector<int>& dp, int v, int w) {
    assert(v > 0);
    for (int j = v; j < ssize(dp); ++j) knapsack_relax(dp[j], dp[j - v], w);
}

inline void knapsack_bounded(vector<int>& dp, int v, int w, int count) {
    assert(v > 0 && count >= 0 && !dp.empty());
    if (!count) return;
    int n = ssize(dp);
    if (count >= (n - 1) / v) return knapsack_unbounded(dp, v, w);
    if (count == 1) return knapsack_01(dp, v, w);
    int len = count * v;
    i128 gain = i128(count) * w;
    for (int r = n; r > 0; r -= len + v) {
        int l = max(0LL, r - len - v);
        // 块内最多取 count 件。倒序处理块，前一块仍为旧值。
        for (int j = l + v; j < r; ++j) knapsack_relax(dp[j], dp[j - v], w);
        if (!l) break;
        for (int i = r - v - 1; i >= r - 2 * v; --i) {
            i128 best = i128(LLONG_MIN) + min<i128>(gain, 0);
            for (int j = i; j >= l; j -= v) {
                if (j >= len && dp[j - len] != LLONG_MIN)
                    best = max(best, dp[j - len] + gain);
                knapsack_relax(dp[j], 0, best);
                best -= w;
            }
        }
    }
}

signed main() {
    vector<int> f(9);
    knapsack_bounded(f, 2, 3, 3);
    assert(f[8] == 9);
}
```

<a id="a165"></a>

### 05.04　分组背包

[`dp/knapsack_group.hpp`](algo/dp/knapsack_group.hpp) · 29 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　一组物品最多取一件，允许零体积。
- **复杂度**　容量 C，组内 m 件，时间 O((C+1)(m+1))，额外空间 O(1)。
- **限制**　体积非负，有限最优状态在 int 内且高于 LLONG_MIN。
- **接口**　knapsack_group(dp,items) 原地更新 dp[0..C]。items 是 (体积,价值) 列表。
- **思路**　倒序分块，在临时块上写最优值。本块和更小容量都从原数组读旧值，所有物品处理完再写回。
- **推导**　一组有两件零体积物品，价值分别为 4 和 8，答案只应加 8。块内把结果写往临时数组，所有候选均从原数组取值。
- **测试**　[dp](tests/dp.cpp)

```cpp
inline void knapsack_relax(int& best, int prev, auto value) {
    int x;
    if (prev == LLONG_MIN) return;
    if (!__builtin_add_overflow(prev, value, &x))
        best = max(best, x);
    else if (value > 0)
        throw overflow_error("knapsack value");
}

inline void knapsack_group(vector<int>& dp, const vector<pair<int, int>>& items) {
    // 只保留一块旧值，容量从大到小处理，零体积也不会重复选。
    constexpr int B = 1024;
    int a[B];
    for (int r = ssize(dp); r > 0; r -= B) {
        int l = max(0LL, r - B);
        copy_n(dp.data() + l, r - l, a);
        for (auto [v, w] : items) {
            assert(v >= 0);
            for (int j = max(v, l); j < r; j++) knapsack_relax(a[j - l], dp[j - v], w);
        }
        copy_n(a, r - l, dp.data() + l);
    }
}

signed main() {
    vector<int> f(9);
    knapsack_group(f, {{0, 4}, {3, 7}});
    assert(f[8] == 7);
}
```

<a id="a166"></a>

### 05.05　有依赖的树上背包

[`dp/tree_knapsack.hpp`](algo/dp/tree_knapsack.hpp) · 48 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　恰选若干点，选一个点必须选它的祖先。
- **复杂度**　最坏时间 O(n(k+1))，额外空间 O(n)。以端点为根的单链只需 O(1+min(n,k)) 时间和空间。
- **限制**　无向连通树，k 非负。任一大小不超过 k 的祖先封闭集权和须在 int 内。边权可下放到深端并额外选根。
- **接口**　tree_knapsack(g,w,k,root) 返回 0 到 min(n,k) 的精确答案。
- **思路**　每段含祖先权和。深到 k 停，叶子合在一起取前若干大。父表只有一个点时接上子表，否则在子表前留出新槽，倒序合并时扣掉重复的祖先权。
- **推导**　处理兄弟时两张表均已计入直到父节点的祖先和，合并必须减去一次。先拓宽再加，父权为 LLONG_MAX、两个孩子权都为零就会击穿直接相加。
- **测试**　[dp_tree](tests/dp_tree.cpp)

```cpp
// f 各段都含祖先的权值。进入时带父点、父表起点和剩余容量。
inline vector<int> tree_knapsack(const vector<vector<int>>& g, const vector<int>& w,
                                 int k, int root = 1) {
    if (g.size() <= 1 || !k) return {0};
    k = min<int>(k, ssize(g) - 1);

    vector<int> f{0};
    vector<array<int, 4>> st{{root, 0, 0, k}};
    while (!st.empty()) {
        auto [u, v, i, c] = st.back();
        st.pop_back();
        if (u) {
            int j = ssize(f);
            f.push_back(f[i] + w[u]);
            // 父表若只含单点，这棵子树的表就是后续答案，无需回溯合并。
            if (i && j != i + 1) st.push_back({0, j, i, c + 1});
            if (c <= 1) continue;
            for (int z : g[u])
                if (z != v) {
                    if (c == 2 || g[z].size() == 1)
                        f.push_back(f[j] + w[z]);
                    else
                        st.push_back({z, u, j, c - 1});
                }
            if (ssize(f) > j + 2) {
                int h = j + min(c, ssize(f) - j);
                partial_sort(f.begin() + j + 1, f.begin() + h, f.end(), greater<>());
                f.resize(h);
                for (int b = j + 2; b < h; b++) f[b] = i128(f[b]) + f[b - 1] - f[j];
            }
        } else {
            // u 为零时回溯，v 存子表起点。留出新增位置，子表接在最终父表之后。
            int x = v - i, y = ssize(f) - v, r = i + min(c, x + y);
            f.insert(f.begin() + v, r - v, LLONG_MIN);
            for (int s = x; s; --s)
                for (int t = min(c - s, y); t; --t) {
                    int& z = f[i + s + t - 1];
                    z = max(z, (int)(i128(f[i + s - 1]) + f[r + t - 1] - f[i]));
                }
            f.resize(r);
        }
    }
    return f;
}

signed main() {
    cout << tree_knapsack({{}, {2}, {1}}, {0, 2, -1}, 2)[2];
}
```

<a id="a167"></a>

### 05.06　换根求加权距离和

[`dp/reroot_distances.hpp`](algo/dp/reroot_distances.hpp) · 28 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　计算以每个点为根时到所有点的距离乘点权之和。
- **复杂度**　时间和空间 O(n)。
- **限制**　无向连通树，边长 1，点权可为负，结果用 i128。点号不超过 INT32_MAX。
- **接口**　reroot_distances(g,w) 返回从 1 起的答案数组，省略 w 时点权为 1。
- **思路**　反向扫父子边，把每条边下方的子树权计入根的距离和。再顺序扫，父槽已是答案而子槽仍是子树权，转移后立即覆盖。
- **推导**　从父移到子 u，子树内各点离根近一，子树外远一。两趟之间把根槽的总权换成根答案。非根槽正好等到自己的转移才失效。
- **测试**　[dp_tree](tests/dp_tree.cpp)
- **整题**　[dp_reroot](examples/dp_reroot.cpp)

```cpp
inline vector<i128> reroot_distances(const vector<vector<int>>& g,
                                     const vector<int>& w = {}) {
    if (g.size() <= 1) return {0};
    vector<pair<int32_t, int32_t>> q;
    q.reserve(g.size());
    q.emplace_back(1, 0);
    for (int i = 0; i < ssize(q); i++) {
        auto [u, p] = q[i];
        for (int v : g[u])
            if (v != p) q.emplace_back(v, u);
    }
    vector<i128> a(g.size());
    u128 sum = 0;
    for (auto [u, p] : views::reverse(q)) {
        a[u] += w.empty() ? 1 : w[u];
        if (!p) break;
        a[p] += a[u];
        sum += a[u];
    }
    u128 total = exchange(a[1], sum);
    for (auto [u, p] : q | views::drop(1)) a[u] = a[p] + total - 2 * a[u];
    return a;
}

signed main() {
    auto d = reroot_distances({{}, {2}, {1}}, {0, -2, 7});
    assert(d[1] == 7 && d[2] == -2);
}
```

<a id="a168"></a>

### 05.07　枚举子掩码

[`dp/submask.hpp`](algo/dp/submask.hpp) · 10 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按数值从大到小枚举 mask 的全部子集。
- **复杂度**　k 个置位，共 2ᵏ 次回调，额外空间 O(1)。
- **限制**　掩码为 u64，含最高位和空集。
- **接口**　for_each_submask(mask,visit) 按值接收回调，忽略其返回值。每个子掩码访问一次，mask=0 也访问一次 0。
- **思路**　减一会清掉最低置位并填满其下各位。与原掩码取交得到紧邻前一个子集。遇零即停。
- **推导**　把集合与它的子集一起枚举，每个元素可以在子集中、仅在外层集合中或不出现，共有 3 的 n 次方种状态。固定最低位所属的一组可以避免重复拆分。
- **测试**　[dp](tests/dp.cpp)

```cpp
inline void for_each_submask(u64 mask, auto visit) {
    for (u64 s = mask;; s = (s - 1) & mask) {
        visit(s);
        if (!s) break;
    }
}

signed main() {
    for_each_submask(5, [](u64 s) { cout << s << " "; });
}
```

<a id="a169"></a>

### 05.08　最小费用集合划分

[`dp/partition_cost.hpp`](algo/dp/partition_cost.hpp) · 35 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　无序划分全部元素，使各非空组费用之和最小。
- **复杂度**　n 个元素，最坏时间 O(3ⁿ)，额外空间 O(2ⁿ)，只存低半张表。
- **限制**　费用表长度为 2ⁿ，零号代价忽略，允许任意 int 费用。空集答案为零。
- **接口**　min_partition_cost(cost) 返回 i128 最小代价。
- **思路**　含最高位的一组留到最后，在低半表只用严格优于拆分的组去更新同最高位的超集。若全组平均费用最低直接返回。低半最多分 n−1 组，可据此缩窄表项。
- **推导**　以 m 为原子组时，只枚举其最高位以下尚未占用的子集 t。t 的最优值已经算好。若 m 已能分得不更贵，逐次拆开即可用更小且含同一最高位的原子组替代。
- **测试**　[dp](tests/dp.cpp)

```cpp
inline i128 min_partition_cost(const vector<int>& cost) {
    assert(has_single_bit(cost.size()));
    u64 h = cost.size() / 2;
    if (!h) return 0;
    i128 n = bit_width(h);
    // 若全组的平均代价最低，任何分组都不会更便宜。
    u64 i = 1;
    while (i < 2 * h && cost[i] * n >= i128(popcount(i)) * cost.back()) ++i;
    if (i == 2 * h) return cost.back();
    auto solve = [&]<class T>(T) {
        vector<T> f(h, numeric_limits<T>::max());
        i128 ans = cost.back();
        for (u64 m = 1; m < h; m++) {
            // 若 m 已能拆成不更贵的若干组，含 m 的方案总可优先选用更小的组。
            if (f[m] > cost[m]) {
                f[m] = cost[m];
                u64 r = 2 * bit_floor(m) - 1 - m;
                for (u64 t = r; t; t = (t - 1) & r)
                    f[m + t] = min(f[m + t], f[t] + cost[m]);
            }
            ans = min(ans, i128(f[m]) + cost[2 * h - 1 - m]);
        }
        return ans;
    };
    // 高半的组费用只在 i128 答案中使用。
    int limit = LLONG_MAX / (n - 1);
    for (u64 i = 1; i < h; ++i)
        if (cost[i] < -limit || cost[i] > limit) return solve(i128{});
    return solve(0LL);
}

signed main() {
    auto v = min_partition_cost({0, 3, 4, 6});
    assert(v == 6);
}
```

<a id="a170"></a>

### 05.09　双面受热与最少翻面

[`dp/min_flips.hpp`](algo/dp/min_flips.hpp) · 67 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　总时长 2n，在 k 个允许的时段内翻面，使两面各受热 n 个单位时间。
- **复杂度**　最坏时间 O((n+1)(k+1))，空间 O(n+1)。
- **限制**　n 非负，2n 在 int 内。k 个互不相交的整数闭区间按时间排列，端点在 [0,2n]，允许同一时段翻多次。须能分配 n+1 格的两行。
- **接口**　min_flips(n,windows) 返回 optional&lt;int&gt;，n=0 得 0，无解返回 nullopt。
- **思路**　先按间距找一到三次翻面，k²≤n 时顺带查四次。短时段逐时刻配对更新。长时段用相邻两块的后缀最小和前缀最小，合并一次与两次翻面的转移。
- **推导**　在时刻 t 翻面，原来上面受热 x 变为 t−x。整段 [l,r] 内只需零、一、两翻。令 g[x] 是 f[x−(r−l)..x] 中的最小值，转移为 min(f[x],g[x]+2,g[r−x]+1)。按受热面把各段分成两组。若两组各有非空真子集总时长相等，交换这些段的受热面就能减少翻面。两组各取真前缀，长度差模 n 互异，故段数之积至多 n。
- **测试**　[dp](tests/dp.cpp)
- **整题**　[dp_flips](examples/dp_flips.cpp)

```cpp
// f[j] 为当前朝上面受热 j 的最小翻面数，g[x] 为 f[x-d..x] 的最小值。
inline optional<int> min_flips(int n, const vector<pair<int, int>>& windows) {
    if (!n) return 0;
    int j = 0, z = 0, u = 0;

    for (auto [l, r] : windows) {
        if (l - u > n) return nullopt;
        if (l <= n && n <= r) return 1;
        if (l > n) {
            while (windows[j].second < l - n) ++j;
            if (windows[j].first <= r - n) return 2;
        }
        z = l == r ? gcd(z, l) : 1;
        u = r;
    }
    if (u < n || n % z) return nullopt;
    int k = windows.size();
    // 三次视作首位为零的四次。固定首尾，查中间两刻的差。
    for (int j = -1; j < (k <= n / k ? k : 0); ++j) {
        auto [a, b] = j < 0 ? pair{0LL, 0LL} : windows[j];
        for (auto [c, d] : windows)
            if (c - b > n) {
                int p = 0;
                for (auto [l, r] : windows) {
                    if (r - a >= n) break;
                    while (windows[p].first <= d - n || windows[p].second - l < c - b - n)
                        ++p;
                    if (windows[p].first - r <= d - a - n) return 3 + (j >= 0);
                }
            }
    }
    // 最少 h 次翻面满足 (h+1)^2 <= 4n+1，另留两格避免无穷加二回绕。
    constexpr uint32_t inf = UINT32_MAX - 2;
    vector<uint32_t> f(n + 1, inf), g(n + 1);
    f[0] = 0;
    for (auto [l, r] : windows) {
        int d = r - l, s = max(0LL, l - n), t = min(n, r);
        if (d <= 2) {
            // 时刻 z 翻面只交换 x 与 z-x 的角色。后一式重复翻面不会改善。
            for (int z = l; z <= r; ++z)
                for (int x = max(0LL, z - n); 2 * x < z; ++x) {
                    f[x] = min(f[x], f[z - x] + 1);
                    f[z - x] = min(f[z - x], f[x] + 1);
                }
        } else {
            // 窗长 d+1，拼相邻块后缀与前缀。右端对齐，最左块可短。
            for (int b = t; b >= s; b -= d + 1) {
                int a = max(s, b - d);
                uint32_t p = inf, q = inf;
                for (int i = a; i <= b; i++) g[i] = p = min(p, f[i]);
                if (b < t)
                    for (int i = b; i > b - d; i--)
                        g[i + d] = min(g[i + d], q = min(q, f[max(s, i)]));
            }
            for (int i = max(0LL, r - n); i <= t; i++)
                f[i] = min({f[i], g[i] + 2, g[r - i] + 1});
        }
        if (f[n] == 4) return 4;
    }
    if (f[n] == inf) return nullopt;
    return f[n];
}

signed main() {
    auto ans = min_flips(4, {{1, 2}, {6, 7}});
    assert(ans && *ans == 2);
}
```

<a id="a171"></a>

### 05.10　双六棋逆向贪心

[`dp/dice_path.hpp`](algo/dp/dice_path.hpp) · 20 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　每步向右走 1 到 m 格，避开禁格。
- **复杂度**　棋盘长 n，时间 O(n)，除步长列表和预留容量外用 O(1) 空间。
- **限制**　按字符串下标从 0 开始。0 可停，1 禁停，起终点均需可停。空盘或 m 为负无解，单格合法棋盘无需移动。
- **接口**　dice_path(board,m) 返回可空的最短步长列表，同长取字典序最小。无解返回 nullopt，单格合法棋盘返回空列表。
- **思路**　从终点反走，每次在能一步到达的范围找最左可停点。成功扫描的范围彼此不交，把步长倒序即得答案。
- **推导**　与任一条最短路从终点往前比较，贪心每个落点都不更靠右，故能用同样少的步数到起点。顺向第一个不同落点更左，意味着这一步更短。正向贪最远并不满足字典序。
- **测试**　[dp](tests/dp.cpp)
- **整题**　[dp_dice](examples/dp_dice.cpp)

```cpp
// 逆推每一步取最左可达点，得到所有最短路中逐坐标最小的落点序列。
inline optional<vector<int>> dice_path(string_view board, int m) {
    if (board.empty() || board.back() != '0' || m < 0) return nullopt;
    vector<int> a;
    if (m) a.reserve((ssize(board) - 1) / m);
    for (int i = ssize(board) - 1; i;) {
        int j = max(0LL, i - m);
        while (board[j] != '0') ++j;
        if (i == j) return nullopt;
        a.push_back(i - j);
        i = j;
    }
    ranges::reverse(a);
    return a;
}

signed main() {
    auto path = dice_path("00010000", 3);
    assert(path && *path == vector<int>({1, 3, 3}));
}
```

<a id="a172"></a>

### 05.11　基环森林与独立集

[`dp/unicyclic.hpp`](algo/dp/unicyclic.hpp) · 58 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　分离每个环及附着树，求最大权独立集。
- **复杂度**　构造和每次求值均为 O(n) 时间与空间。
- **限制**　无向图每个分量恰有一个环，允许平行边。自环在邻接表出现两次。最优权值须在 int 内。
- **接口**　Unicyclic(g) 提供 cycles、component、parent 与剥叶序 order。环号从 1 起，环内从 0 起，环上 parent 为 0。非法分量抛 invalid_argument。independent_set(w) 允许空集。
- **思路**　负度数原地变父亲。剥叶时把该点增益加进答案，从父亲权中减去。环首尾至少禁一个，平行做两条去端路径。
- **推导**　一条叶边删去后，父亲若不选就能获得叶子的非负增益。把增益预先算入总和，父亲若被选则扣回。自环点不能选，两条去端路径都为空。
- **测试**　[dp_tree](tests/dp_tree.cpp)

```cpp
struct Unicyclic {
    vector<int> parent, component, order;
    vector<vector<int>> cycles{{}};
    Unicyclic(const vector<vector<int>>& g) : parent(g.size()), component(g.size()) {
        int n = ssize(g) - 1;
        // parent 先保存负度数，剥下时改成父亲，环上最后留零。
        for (int i = 1; i <= n; i++)
            if ((parent[i] = -ssize(g[i])) == -1) order.push_back(i);
        for (int i = 0; i < ssize(order); i++) {
            int u = order[i];
            for (int v : g[u])
                if (parent[v] < 0) {
                    parent[u] = v;
                    if (++parent[v] == -1) order.push_back(v);
                }
        }
        for (int i = 1; i <= n; i++)
            if (parent[i] <= 0 && !component[i]) {
                int id = ssize(cycles), u = i;
                cycles.emplace_back();
                while (u) {
                    if (parent[u] != -2) throw invalid_argument("not unicyclic");
                    parent[u] = 0;
                    component[u] = id;
                    cycles.back().push_back(u);
                    int x = 0;
                    for (int v : g[u])
                        if (parent[v] < 0) x = v;
                    u = x;
                }
            }
        for (int u : views::reverse(order)) component[u] = component[parent[u]];
    }
    int independent_set(vector<int> w) const {
        int ans = 0;
        // 删去的点贡献增益，父节点若选它自己，就必须失去这份增益。
        for (int u : order) {
            int x = max(0LL, w[u]);
            ans += x;
            auto& y = w[parent[u]];
            y = max(0LL, y) - x;
        }
        for (auto& r : cycles) {
            int a = 0, b = 0, c = 0, d = 0;
            for (int i = 1; i < ssize(r); i++) {
                a = exchange(b, max(b, a + w[r[i - 1]]));
                c = exchange(d, max(d, c + w[r[i]]));
            }
            ans += max(b, d);
        }
        return ans;
    }
};

signed main() {
    Unicyclic u({{}, {2, 2}, {1, 1}});
    cout << u.independent_set({0, 7, 8});
}
```

<a id="a173"></a>

### 05.12　斜率优化

[`dp/lower_hull.hpp`](algo/dp/lower_hull.hpp) · 50 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　动态插入点 (x,y)，查询 y-kx 的最小值。
- **复杂度**　插入均摊 O(1)，查询 O(log n)，单调查询均摊 O(1)，空间 O(n)。
- **限制**　点的 x 非降，x、y、k 为 i128。仅非空时可查，返回最小值的低 128 位。用过 query_increasing(K) 后，包括普通查询在内的所有后续 k 都须 ≥K。
- **接口**　LowerHull h。h.add(x,y) 插入，h.query(k) 二分，h.query_increasing(k) 单调移动。已知点数可先 h.h.reserve(n) 预留斜率表。
- **思路**　横坐标不同时，两条直线相交处的 k 向上取整，就是新点首次不劣的整数斜率。不晚于栈顶起点就弹栈。坐标用双端队列，另用连续数组二分斜率。过期斜率占一半才整批删除。
- **推导**　交点分子可能超出有符号 128 位，先判正负再用无符号数求幅值。正分子用先减一再除再加一，负分子先取幅值的下整。最优点选定后只取求值的低 128 位即可。
- **测试**　[dp_optimization](tests/dp_optimization.cpp)
- **整题**　[dp_layout](examples/dp_layout.cpp) · [dp_schedule](examples/dp_schedule.cpp)

```cpp
struct LowerHull {
    struct Point {
        i128 x, y;
        i128 eval(i128 k) const { return u128(y) - u128(k) * x; }
    };
    // 点依次对应 h[first..]。h 只存每点首次取优的整数斜率。
    deque<Point> p;
    vector<i128> h;
    int first = 0;
    void add(i128 x, i128 y) {
        constexpr u128 B = u128(1) << 127;
        i128 t = 0;
        while (!p.empty()) {
            auto [u, v] = p.back();
            assert(x >= u);
            if (x == u && y >= v) return;
            if (x > u) {
                u128 d = u128(x) - u;
                bool up = y > v;
                u128 a = up ? u128(y) - v - 1 : u128(v) - y;
                if (d > 1) a /= d;
                if (up && a >= B - 1) return;
                t = up ? a + 1 : -min(a, B);
                if (t > h.back()) break;
            }
            p.pop_back();
            h.pop_back();
        }
        h.push_back(p.empty() ? i128(B) : t);
        p.push_back({x, y});
    }
    i128 query(i128 k) const {
        auto a = h.begin() + first;
        return p[upper_bound(a, h.end(), k) - a - 1].eval(k);
    }
    // 调用后，连普通查询的斜率也不能低于本次 k。
    i128 query_increasing(i128 k) {
        while (first + 1 < ssize(h) && h[first + 1] <= k) ++first, p.pop_front();
        if (first * 2 >= ssize(h)) h.erase(h.begin(), h.begin() + first), first = 0;
        return p.front().eval(k);
    }
};

signed main() {
    LowerHull h;
    h.add(0, 0);
    h.add(2, 3);
    auto ans = h.query(2);
    assert(ans == -1);
}
```

<a id="a174"></a>

### 05.13　动态树上最大权独立集

[`dp/dynamic_independent_set.hpp`](algo/dp/dynamic_independent_set.hpp) · 92 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　单点赋权后在线维护树的最大权独立集。
- **复杂度**　构造 O(n)，单点修改最坏 O(log(n+1))，查询 O(1)，空间 O(n)。
- **限制**　连通树，允许空集，负权按 0 处理。各次最优值不超过 LLONG_MAX，点号不超过 INT32_MAX。
- **接口**　DynamicIndependentSet(g,w)，set(u,w) 赋值，best() 查询最优值。
- **思路**　每条重链只扣轻儿子增益，化为路径独立集。按子树质量平分，链内维护四个端点条件，跨轻边只传链首增益差。
- **推导**　矩阵两行表示允许、禁止链首，两列表示禁止、允许链尾。链首增益为 b−d。父号为负时跨链。结点质量等于子树大小减去重儿子大小，任意连续两层至少减半。
- **测试**　[dp_tree](tests/dp_tree.cpp)
- **整题**　[dp_party](examples/dp_party.cpp)

```cpp
struct DynamicIndependentSet {
    struct Mat {
        int a = 0, b = 0, c = LLONG_MIN, d = 0;
        int gain() const { return b - d; }
        bool operator==(const Mat&) const = default;
    };
    struct Node {
        int32_t l = 0, r = 0, p = 0;
        int w = 0, x = 0;
        Mat f;
    };
    vector<Node> t;
    i128 ans = 0;
    // 链内只看扣除轻儿子增益后的权值。矩阵第 2 列是允许和禁止链首的答案。
    void pull(int u) {
        auto& z = t[u];
        auto [a, b, c, d] = t[z.l].f;
        auto [e, f, g, h] = t[z.r].f;
        int x = max(0LL, z.x), p = max(b, a + x), q = max(d, c + x);
        z.f = {max(b + e, p + g), max(b + f, p + h), max(d + e, q + g),
               max(d + f, q + h)};
    }
    DynamicIndependentSet(const vector<vector<int>>& g, const vector<int>& w)
        : t(g.size()) {
        if (g.size() <= 1) return;
        vector<int32_t> q(g.size());
        int end = 1;
        q[0] = 1;
        for (int i = 0; i < end; i++) {
            int u = q[i];
            t[u].w = t[u].x = max(0LL, w[u]);
            for (int v : g[u])
                if (v != t[u].p) t[v].p = u, q[end++] = v;
        }
        // 建链前 l 是当前最大儿子，r 是子树大小。按轻子树权重平分。
        auto build = [&](auto&& self, int l, int r, int p) -> int {
            if (l == r) return 0;
            int h = ((int)t[q[l]].r + t[q[r]].r) / 2;
            int m = partition_point(q.begin() + l + 1, q.begin() + r,
                                    [&](int v) { return t[v].r > h; }) -
                    q.begin() - 1;
            int u = q[m];
            auto& z = t[u];
            z.p = p;
            z.l = self(self, l, m, u);
            z.r = self(self, m + 1, r, u);
            pull(u);
            return u;
        };
        while (end) {
            auto u = q[--end];
            int p = t[u].p;
            ++t[u].r;
            if (p) {
                t[p].r += t[u].r;
                if (t[u].r > t[t[p].l].r) swap(u, t[p].l);
            }
            if (!u) continue;
            // 已弹出的后缀正好容纳落选重儿子的整条链。末尾另留 0。
            int j = end;
            for (; u; u = t[u].l) q[j++] = u;
            q[j] = 0;
            auto f = t[build(build, end, j, -p)].f;
            ans += f.b;
            t[p].x -= f.gain();
        }
    }
    void set(int u, int w) {
        w = max(0LL, w);
        t[u].x += w - exchange(t[u].w, w);
        while (u) {
            auto& z = t[u];
            auto old = z.f;
            pull(u);
            if (old == z.f) break;
            // 负父标记一条轻边，跨链只需传播链首增益的差。
            if (z.p <= 0) {
                ans += z.f.b - old.b;
                if (old.gain() == z.f.gain()) break;
                t[-z.p].x += old.gain() - z.f.gain();
            }
            u = abs(z.p);
        }
    }
    int best() const { return ans; }
};

signed main() {
    DynamicIndependentSet t({{}, {2}, {1}}, {0, 1, 2});
    t.set(2, 5);
    cout << t.best();
}
```

<a id="a175"></a>

### 05.14　决策分治与前 k 大和

[`dp/top_k_penalty.hpp`](algo/dp/top_k_penalty.hpp) · 99 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　对每个 k 选择 k 项，使所选 a 的和减去最大的 b 取最大值。
- **复杂度**　时间 O(n log(n+1))，空间 O(n)。
- **限制**　输入无占位，a 和 b 可为任意 int。按值传入，允许 move。结果用 i128，编号从 1 起，零号为 0。
- **接口**　top_k_penalty(items) 同时返回所有 k 的最优值。
- **思路**　按 b 排序，最长最优前缀不随 k 增大而缩短。分治 k，按 a 的秩每 64 项压成一字，只串起非空字。删点时一步补位，回溯时逆序接回。
- **推导**　前缀扩大一项不会减小前 k 大的和，对 k 的增量即第 k+1 大也不会减小。因此并列取最右，最优前缀长度单调。缩短前缀时若当前和减最小允许罚分都不能严格改善，就不必再删。等罚分区间直接用最长前缀。
- **测试**　[dp_optimization](tests/dp_optimization.cpp)
- **整题**　[dp_choose](examples/dp_choose.cpp)

```cpp
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

// 按 b 取前 len 项，链按 a 降序。s 为前 k 大之和，p 指向第 k 大。
inline vector<i128> top_k_penalty(vector<pair<int, int>> a) {
    int n = a.size();
    auto sort_key = [&] {
        vector<pair<int, int>> buf;
        radix_sort(a, buf);
    };
    if (!ranges::is_sorted(a, greater<>(), &pair<int, int>::first)) {
        sort_key();
        ranges::reverse(a);
    }
    vector<i128> ans;
    if (ranges::is_sorted(a, {}, &pair<int, int>::second)) {
        ans.resize(n + 1);
        i128 s = 0;
        for (int i = 1; i <= n; i++) ans[i] = (s += a[i - 1].first) - a[i - 1].second;
        return ans;
    }
    int z = n / 64 + 2;
    vector<int> t(n + 1), prev(z), next(z);
    vector<u64> bit(z, ~0ULL);
    for (int i = 1; i < z; i++) prev[i] = i - 1, next[i - 1] = i;
    // 非空字串成双向链。秩 0 和末尾多出的位是哨兵，左右都严格越过 p。
    auto right = [&](int p) {
        int i = p / 64;
        u64 w = bit[i] & (~1ULL << (p % 64));
        if (!w) w = bit[i = next[i]];
        return i * 64 + countr_zero(w);
    };
    auto left = [&](int p) {
        int i = p / 64;
        u64 w = bit[i] & ((1ULL << (p % 64)) - 1);
        if (!w) w = bit[i = prev[i]];
        return i * 64 + 63 - countl_zero(w);
    };
    for (int i = 1; i <= n; ++i) {
        t[i] = a[i - 1].first;
        a[i - 1] = {a[i - 1].second, i};
    }
    sort_key();
    ans.resize(n + 1);
    int len = n;
    auto solve = [&](auto&& self, int l, int r, int lo, int hi, int k, int p,
                     i128 s) -> void {
        if (l > r) return;
        // 删除的逆序恰是恢复顺序，断开的字还记得左右邻居。
        while (len < hi) {
            int j = a[len++].second;
            int i = j / 64;
            if (!bit[i]) next[prev[i]] = prev[next[i]] = i;
            bit[i] |= 1ULL << (j % 64);
        }
        bool flat = a[lo - 1].first == a[hi - 1].first;
        int m = flat ? l : (l + r) / 2, b = hi, q = max(lo, m);
        while (k > m) --k, s -= t[p], p = left(p);
        while (k < m) ++k, p = right(p), s += t[p];
        ans[m] = s - a[hi - 1].first;
        if (flat) {
            while (k < r) p = right(p), s += t[p], ans[++k] = s - a[hi - 1].first;
            return;
        }
        int chosen = p, full = p;
        i128 sum = s;
        // 缩短时前 m 大和不增，罚值不小于第 q 项，同分保留较长前缀。
        while (len > q && s - a[q - 1].first > ans[m]) {
            int j = a[--len].second;
            int i = j / 64;
            if (!(bit[i] ^= 1ULL << (j % 64)))
                next[prev[i]] = next[i], prev[next[i]] = prev[i];
            if (j <= p) p = right(p), s += i128(t[p]) - t[j];
            i128 z = s - a[len - 1].first;
            if (z > ans[m]) ans[m] = z, b = len, chosen = p;
        }
        self(self, l, m - 1, lo, b, m, chosen, ans[m] + a[b - 1].first);
        self(self, m + 1, r, b, hi, m, full, sum);
    };
    solve(solve, 1, n, 1, n, 0, 0, 0);
    return ans;
}

signed main() {
    auto scores = top_k_penalty({{5, 3}, {2, 1}});
    assert(scores[1] == 2 && scores[2] == 4);
}
```

<a id="a176"></a>

### 05.15　决策单调性与在线矩阵搜索

[`dp/monotone_dp.hpp`](algo/dp/monotone_dp.hpp) · 56 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求 f[i]=min(f[j]+cost(j,i))，其中 j&lt;i 且 f[0]=0。
- **复杂度**　O(n) 次代价调用和 O(n) 额外时间，空间 O(n)。
- **限制**　n ≥ 0。对任意两列 a&lt;b，从 i&gt;b 起若 f[b]+cost(b,i) 不大于 f[a]+cost(a,i)，后续各行也必须如此。cost 无副作用，返回类型须能容纳所有候选值。
- **接口**　monotone_dp(n,cost) 返回 f 和最右前驱 p，均长 n+1。只在 0 ≤ j &lt; i ≤ n 时询问 cost(j,i)。
- **思路**　先在偶数行少算最后一列，夹住相邻奇行的最优列。每两行合入两列，按栈槽对应的行淘汰，规模逐层减半。不同层按最低位交错存栈。
- **推导**　只看整行最优列单调不够。四行代价依次为 0、01、102、1230，每个数字为一格，最优列为 0、0、1、3，第三行却会漏掉列 1。四边形不等式足以保证任两列的条件。
- **测试**　[dp_optimization](tests/dp_optimization.cpp)

```cpp
// f[i] 取最小，平局选最右列。新列一旦不劣，之后始终不劣。
inline auto monotone_dp(int n, auto cost) {
    vector<decltype(cost(0LL, 1LL))> f(n + 1);
    vector<int> p(n + 1);
    int l[64]{}, t[64]{};
    auto val = [&](int j, int i) { return f[j] + cost(j, i); };
    // 只剩一列时直接比两端，遇到内部交点再用线性矩阵搜索。
    for (int i = 1, j = 0; i <= n; i++) {
        f[i] = val(j, i);
        if (i > 1) {
            if (auto y = val(i - 1, i); y <= f[i])
                j = i - 1, f[i] = y;
            else if (val(i - 1, n) <= val(j, n))
                break;
        }
        p[i] = j;
        if (i == n) return pair{move(f), move(p)};
    }
    vector<int> q(n);
    for (int h = 0, d = 1; d <= n; h++, d *= 2) t[h] = d, f[d] = val(p[d] = 0, d);
    for (int i = 1; i < n; i++) {
        int d = 1, h = 0;
        auto col = [&](int j) { return h ? q[j + d / 2] : j; };
        // 子层栈槽 k 是 d 的奇数倍。借 f[k] 存列 q[k] 在 k+d 行的值。
        while (!(i & d) && i + 2 * d <= n) {
            int& k = t[h];
            for (int x : {col(i - d), col(i)}) {
                while (k >= i + d && val(x, k + d) <= f[k]) k -= 2 * d;
                if (k + 3 * d <= n) k += 2 * d, q[k] = x, f[k] = val(x, k + d);
            }
            d *= 2;
            h++;
        }
        // 偶行补最后一列，奇行扫相邻偶行的最优列之间。
        for (; d; d /= 2, h--) {
            int &a = l[h], r = i + d;
            if (i & d) {
                auto y = h ? f[r - d / 2] : val(i, r);
                if (y <= f[r]) a = i, p[r] = col(i), f[r] = y;
            } else {
                int b = r + d <= n ? p[r + d] : col(i);
                f[r] = val(p[r] = col(a), r);
                while (col(a) < b) {
                    int x = col(a += d);
                    if (auto y = val(x, r); y <= f[r]) p[r] = x, f[r] = y;
                }
            }
        }
    }
    return pair{move(f), move(p)};
}

signed main() {
    auto [f, pre] = monotone_dp(5, [](int j, int i) { return (i - j) * (i - j); });
    assert(f[5] == 5 && pre[5] == 4);
}
```

<a id="a177"></a>

### 05.16　等值对分段与均值选价

[`dp/equal_pairs.hpp`](algo/dp/equal_pairs.hpp) · 80 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　恰分 k 个连续非空段，使各段内相等元素对数之和最小。
- **复杂度**　最坏 O(n log²(n+1)) 时间，O(n) 空间，含离散化。
- **限制**　a[1..n]，0 号占位。全序列等值对数须在有符号 64 位内。k 段均非空，空序列允许 k=0。
- **接口**　min_equal_pairs(a,k) 返回最小对数，无合法切分时返回空。不改动 a。值在 [0,n] 内可略掉离散化，直接令 id 引用 a。
- **思路**　每多一段收同一价格。最左最优切点单调，两个移动窗口分治求值。多切一段省下的代价非增，下一轮按剩余收益的均值分组，平局须取最少段。
- **推导**　只需两个端点的代价，不必真的建收益数组。相同元素对各自只跨某些分界，省下的总数随段数增加而边际递减。新价格和旧价格相同即可收尾。
- **测试**　[dp_optimization](tests/dp_optimization.cpp)
- **整题**　[dp_pairs](examples/dp_pairs.cpp)

```cpp
struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

// 每多一段收 price。p 先当频数表，再存最左前驱，平局取最少段。
inline optional<int> min_equal_pairs(const vector<int>& a, int k) {
    int n = max<int>(0, ssize(a) - 1);
    if (k == n) return 0;
    if (k < 1 || k > n) return nullopt;
    vector<int> key;
    if (ranges::any_of(a | views::drop(1), [&](int x) { return x < 0 || x > n; }))
        key = Ranks(a).id;
    const auto& id = key.empty() ? a : key;
    vector<int> p(n + 1), f(n + 1), base(n + 1);
    for (int i = 1; i <= n; i++) base[i] = base[i - 1] + p[id[i]]++;
    int all = base[n];
    if (k == 1 || !all) return all;
    int lo = 1, hi = n, x = all, y = 0, price = all / k / k;
    for (;;) {
        ranges::fill(p, 0);
        f = base;
        f[0] = -price;
        auto old = [&, c = vector<int>(n + 1), l = 0LL, r = 0LL, v = 0LL](int i, int a,
                                                                          int b) mutable {
            int best = f[i] - price;
            if (a > b || f[a] >= best) return;
            while (l > a) v += c[id[l--]]++;
            while (r < i) v += c[id[++r]]++;
            while (l < a) v -= --c[id[++l]];
            while (r > i) v -= --c[id[r--]];
            for (; a <= b && f[a] < best; ++a) {
                int q = f[a] + v;
                if (q < best) best = q, p[i] = a;
                v -= --c[id[++l]];
            }
            f[i] = best + price;
        };
        // 旧切点按先序扫，新切点按中序扫，各用一个窗口。
        auto fresh = old;
        auto rec = [&](auto&& self, int l, int r) -> void {
            if (l == r) return;
            int m = (l + r) / 2;
            // f[r] 已考虑 [0,l) 的切点。先补 m，再用 [l,m] 更新 r。
            old(m, max(1LL, p[l - 1]), p[r]);
            self(self, l, m);
            fresh(r, max(l, p[m]), m);
            self(self, m + 1, r);
        };
        rec(rec, 1, n);
        int s = 0;
        for (int i = n; i; i = p[i]) ++s;
        int cost = f[n] - (s - 1) * price;
        if (s == k) return cost;
        if (s < k)
            lo = s, x = cost;
        else
            hi = s, y = cost;
        // x 与 y 是分 lo、hi 段的原价。下次收费取这段边际收益的均值。
        int z = (x - y) / (hi - lo);
        if (price == z) return f[n] - (k - 1) * price;
        price = z;
    }
}

signed main() {
    auto cost = min_equal_pairs({0, 2, 2, 2}, 2);
    assert(cost && *cost == 1);
}
```

<a id="math"></a>

## 数论

<a id="a178"></a>

### 06.01　由质因子枚举约数

[`math/divisors.hpp`](algo/math/divisors.hpp) · 21 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从带重数的质因子列表生成全部正约数。
- **复杂度**　约数个数为 D，时间与空间 O(D)。
- **限制**　同一质数连续出现，原数为不超过 LLONG_MAX 的正整数。
- **接口**　divisors_from_factors(factors) 返回无序列表，空列表代表 1。
- **思路**　首趟每换一种质因子就记下当前长度 b，组内每项都使长度增加 b。次趟从前移 b 位的数直接乘出新约数。
- **测试**　[math](tests/math.cpp) · [math_boundaries](tests/math_boundaries.cpp)

```cpp
inline vector<int> divisors_from_factors(const vector<int>& factors) {
    auto fill = [&](int* d) {
        int n = 1, b = 0, p = 0;
        for (int x : factors) {
            if (x != p) p = x, b = n;
            if (d)
                for (int j = n; j < n + b; ++j) d[j] = d[j - b] * x;
            n += b;
        }
        return n;
    };
    vector<int> d(fill(nullptr));
    d[0] = 1;
    fill(d.data());
    return d;
}

signed main() {
    auto d = divisors_from_factors({2, 2, 3});
    assert(d.size() == 6);
}
```

<a id="a179"></a>

### 06.02　线性筛与约数

[`math/sieve.hpp`](algo/math/sieve.hpp) · 49 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　批量求最小质因子、质数表及约数。
- **复杂度**　建表时间和空间 O(n)，分解 O(log x)，枚举约数另加 O(D)。
- **限制**　默认 Sieve 两表为有符号 32 位，0 ≤ n ≤ INT32_MAX。需更宽用 PrimeTable&lt;int&gt;。查询 1 到 n，min_prime[1] 为 0。
- **接口**　Sieve(n)，primes 是质数列表，min_prime[x] 是最小质因子，factors(x) 和 divisors(x) 返回列表。
- **思路**　先填偶数，再只用奇质数乘奇数，乘到最小质因子即停。x 超过 n/3 就无须生成乘积。
- **推导**　奇合数 y 唯一来自 x = y / p，其中 p 是 y 的最小质因子。p 不超过 x 的最小质因子，所以内层一定及时停下。带重数的质因子个数不超过 62，查询时暂存后一次分配。
- **测试**　[math](tests/math.cpp) · [math_boundaries](tests/math_boundaries.cpp)
- **整题**　[graph_coprime_cards](examples/graph_coprime_cards.cpp)

```cpp
inline vector<int> divisors_from_factors(const vector<int>& factors) {
    auto fill = [&](int* d) {
        int n = 1, b = 0, p = 0;
        for (int x : factors) {
            if (x != p) p = x, b = n;
            if (d)
                for (int j = n; j < n + b; ++j) d[j] = d[j - b] * x;
            n += b;
        }
        return n;
    };
    vector<int> d(fill(nullptr));
    d[0] = 1;
    fill(d.data());
    return d;
}

template <class T> struct PrimeTable {
    vector<T> min_prime, primes;
    explicit PrimeTable(int n) : min_prime(n + 1) {
        assert(n >= 0 && n <= numeric_limits<T>::max());
        if (n >= 2) primes.push_back(2);
        for (int i = 2; i <= n; i += 2) min_prime[i] = 2;
        for (int x = 3; x <= n; x += 2) {
            if (!min_prime[x]) primes.push_back(min_prime[x] = x);
            if (x > n / 3) continue;
            for (int i = 1;; i++) {
                int p = primes[i];
                if (p > n / x) break;
                min_prime[x * p] = p;
                if (p == min_prime[x]) break;
            }
        }
    }
    vector<int> factors(int x) const {
        assert(x > 0 && x < ssize(min_prime));
        int f[63], k = 0;
        while (int p = min_prime[x]) f[k++] = p, x /= p;
        return {f, f + k};
    }
    vector<int> divisors(int x) const { return divisors_from_factors(factors(x)); }
};
using Sieve = PrimeTable<int32_t>;

signed main() {
    Sieve s(100);
    auto d = s.divisors(60);
    assert(d.size() == 12 && s.min_prime[49] == 7);
}
```

<a id="a180"></a>

### 06.03　竞赛整数判素与分解

[`math/pollard_rho.hpp`](algo/math/pollard_rho.hpp) · 94 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　保留原有 Miller–Rabin 判素与 Pollard Rho 分解。
- **复杂度**　判素 O(log n)，分解为随机过程，运行时间不固定。递归和因子列表空间 O(log n)，列举约数另计输出。
- **限制**　仅用于正的有符号 64 位整数，分解无确定最坏时间保证，1 的质因子列表为空。
- **接口**　PollardRho(seed) 可指定种子，is_prime(x)、factors(x)、divisors(x) 分别判素、分解和列举约数。
- **思路**　模乘提升到 i128，每次调用独立保存因子，重复质因子按重数返回。
- **测试**　[math](tests/math.cpp)

```cpp
inline vector<int> divisors_from_factors(const vector<int>& factors) {
    auto fill = [&](int* d) {
        int n = 1, b = 0, p = 0;
        for (int x : factors) {
            if (x != p) p = x, b = n;
            if (d)
                for (int j = n; j < n + b; ++j) d[j] = d[j - b] * x;
            n += b;
        }
        return n;
    };
    vector<int> d(fill(nullptr));
    d[0] = 1;
    fill(d.data());
    return d;
}

// 原模板的 Miller–Rabin 与 Pollard Rho，仅处理有符号 64 位竞赛整数。
struct PollardRho {
    mt19937_64 rng;
    explicit PollardRho(u64 seed = chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {}

    static int power(i128 x, int k, int mod) {
        int ans = 1;
        while (k) {
            if (k & 1) ans = ans * x % mod;
            x = x * x % mod;
            k >>= 1;
        }
        return ans;
    }

    static bool is_prime(int n) {
        if (n == 2) return true;
        if (n < 2 || n % 2 == 0) return false;
        constexpr int bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
        int d = n - 1, k = 0;
        while (d % 2 == 0) d /= 2, ++k;
        for (int a : bases) {
            if (a % n == 0) continue;
            int x = power(a, d, n);
            if (x == 1 || x == n - 1) continue;
            for (int j = 1; j < k && x != n - 1; ++j) x = static_cast<i128>(x) * x % n;
            if (x != n - 1) return false;
        }
        return true;
    }

    vector<int> factors(int n) {
        if (n < 1) throw invalid_argument("positive integer required");
        vector<int> result;
        auto split = [&](auto&& self, int x) -> void {
            if (x == 1) return;
            if (is_prime(x)) {
                result.push_back(x);
                return;
            }
            int d = x;
            while (d == x) d = divisor(x);
            self(self, d);
            self(self, x / d);
        };
        split(split, n);
        ranges::sort(result);
        return result;
    }
    vector<int> divisors(int n) { return divisors_from_factors(factors(n)); }

    int divisor(int n) {
        if (n % 2 == 0) return 2;
        int c = uniform_int_distribution<int>(1, n - 1)(rng);
        int x = 0;
        for (int k = 1; k <= n;) {
            int y = x, s = 1;
            for (int i = 1; i <= k; ++i) {
                x = (static_cast<i128>(x) * x + c) % n;
                s = static_cast<i128>(s) * abs(x - y) % n;
                if (i % 127 == 0 || i == k) {
                    int d = gcd(s, n);
                    if (d > 1) return d;
                }
            }
            if (k > n / 2) break;
            k *= 2;
        }
        return n;
    }
};

signed main() {
    PollardRho p(42);
    auto f = p.factors(360);
}
```

<a id="a181"></a>

### 06.04　线性预处理逆元

[`math/inverses.hpp`](algo/math/inverses.hpp) · 21 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　一次计算 1 到 n 的模逆元。
- **复杂度**　时间与空间 O(n)。
- **限制**　p 是质数，0 &lt;= n &lt; p，位置 0 未定义逆元。
- **接口**　inverses(n,p) 返回 1 起的逆元表。
- **思路**　前半表按偶奇成对填。偶数下标复用一半处的值，奇数沿用上次商并将余数减去两倍商，变负才重除。后半表取相反数。
- **推导**　i 为偶数时，令 x 是 i/2 的逆元。若 x 为奇数先加 p，再除 2 就得到 i 的逆元。加法用 u64，和小于 2p。p=2 时前半表只有 1，不进入主循环。
- **测试**　[math](tests/math.cpp) · [math_boundaries](tests/math_boundaries.cpp)

```cpp
// p 是质数，0 ≤ n < p。每轮先偶后奇。
inline vector<int> inverses(int n, int p) {
    assert(0 <= n && n < p && p >= 2);
    vector<int> inv(n + 1);
    if (n) inv[1] = 1;
    int m = min(n, p / 2);
    for (int i = 2, q = 0, r = -1; i <= m; i++) {
        u64 x = inv[i / 2];
        inv[i] = (x + (x & 1) * p) >> 1;
        if (++i > m) break;
        // 相邻奇数相差 2。新余数非负时商不变。
        if ((r -= 2 * q) < 0) q = p / i, r = p % i;
        inv[i] = p - (p <= UINT32_MAX ? u64(q) * inv[r] % p : u128(q) * inv[r] % p);
    }
    for (int i = m + 1; i <= n; i++) inv[i] = p - inv[p - i];
    return inv;
}

signed main() {
    cout << inverses(6, 7)[2];
}
```

<a id="a182"></a>

### 06.05　扩展欧几里得

[`math/exgcd.hpp`](algo/math/exgcd.hpp) · 20 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求非负 gcd 和满足 ax+by=gcd 的贝祖系数。
- **复杂度**　时间 O(log(max(&#124;a&#124;,&#124;b&#124;)+1))，额外空间 O(1)。
- **限制**　输入为任意有符号 64 位数。含最小负数，gcd 可能为 2 的 63 次方，返回字段用 i128。
- **接口**　exgcd(a,b) 返回 gcd,x,y。两输入皆为零时返回 0,1,0。
- **思路**　迭代交换两行系数。除数到 ±1 就直接取该行，避开最小负数除以 −1 和最后无用的大系数。
- **推导**　设当前两余数绝对值为 R,S，下一余数绝对值为 T。相应的第一列系数绝对值为 X,U,V。相邻行列式绝对值为 1，故 &#124;b&#124; = SV + TU。S ≥ 2 时，新系数及中间乘积至多为 2 的 62 次方。
- **测试**　[math](tests/math.cpp) · [math_boundaries](tests/math_boundaries.cpp)

```cpp
struct Bezout {
    i128 gcd, x, y;
};
inline Bezout exgcd(int a, int b) {
    int x = 1, y = 0, u = 0, v = 1;
    while (b) {
        if (b == 1 || b == -1) return {1, b * u, b * v};
        int q = a / b;
        a = exchange(b, a % b);
        x = exchange(u, x - q * u);
        y = exchange(v, y - q * v);
    }
    if (a < 0) return {-i128(a), -x, -y};
    return {a, x, y};
}

signed main() {
    auto [d, x, y] = exgcd(30, 18);
    assert(d == 6 && 30 * x + 18 * y == d);
}
```

<a id="a183"></a>

### 06.06　二元一次方程的正解

[`math/positive_solutions.hpp`](algo/math/positive_solutions.hpp) · 38 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计 ax+by=c 的正整数解与各变量极值。
- **复杂度**　时间 O(log(max(a,b)+1))，额外空间 O(1)。
- **限制**　a,b 正，c 可为负。无整数解时返回空。有整数解却无全正解时 count 和两最大值为 0，两最小值是分别可取的最小正数。
- **接口**　positive_solutions(a,b,c) 返回可选的 count,min_x,min_y,max_x,max_y，均为 i128。
- **思路**　约去最大公因子，先求最小正 x 并还原对应的 y，再按步长求另一端。
- **测试**　[math](tests/math.cpp) · [math_boundaries](tests/math_boundaries.cpp)
- **整题**　[math_diophantine](examples/math_diophantine.cpp)

```cpp
struct Bezout {
    i128 gcd, x, y;
};
inline Bezout exgcd(int a, int b) {
    int x = 1, y = 0, u = 0, v = 1;
    while (b) {
        if (b == 1 || b == -1) return {1, b * u, b * v};
        int q = a / b;
        a = exchange(b, a % b);
        x = exchange(u, x - q * u);
        y = exchange(v, y - q * v);
    }
    if (a < 0) return {-i128(a), -x, -y};
    return {a, x, y};
}

struct PositiveSolutions {
    i128 count, min_x, min_y, max_x, max_y;
};
// 仅没有正整数解时仍返回 x、y 各自最小的正值。
inline optional<PositiveSolutions> positive_solutions(int a, int b, int c) {
    assert(a > 0 && b > 0);
    auto [d, x, y] = exgcd(a, b);
    int g = d;
    if (c % g) return nullopt;
    a /= g, b /= g, c /= g;
    x = x * c % b;
    if (x <= 0) x += b;
    y = (c - a * x) / b;
    if (y <= 0) return PositiveSolutions{0, x, y % a + a, 0, 0};
    int k = ((int)y - 1) / a;
    return PositiveSolutions{k + 1, x, y - a * k, x + b * k, y};
}

signed main() {
    auto s = positive_solutions(2, 3, 12);
    assert(s && s->count == 1 && s->min_x == 3);
}
```

<a id="a184"></a>

### 06.07　中国剩余定理与扩展形式

[`math/crt.hpp`](algo/math/crt.hpp) · 47 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求同余方程组最小非负解及周期，模数无需互质。
- **复杂度**　m 个方程、模数上界 M，时间 O(m log(M+1))，额外空间 O(1)。
- **限制**　模数非正抛 invalid_argument。顺序合并，每步先判矛盾，兼容时若周期超过有符号 64 位再抛 overflow_error。
- **接口**　crt(equations) 接受 (模数,余数) 列表，返回可空的 residue 与 modulus，无解为空。
- **思路**　先规范余数，让 m 为较大模数。小模数整除它时直接核对。其余情况解出 x+km 中的最小非负 k，更新值已小于新周期。
- **测试**　[math](tests/math.cpp) · [math_boundaries](tests/math_boundaries.cpp)

```cpp
struct Bezout {
    i128 gcd, x, y;
};
inline Bezout exgcd(int a, int b) {
    int x = 1, y = 0, u = 0, v = 1;
    while (b) {
        if (b == 1 || b == -1) return {1, b * u, b * v};
        int q = a / b;
        a = exchange(b, a % b);
        x = exchange(u, x - q * u);
        y = exchange(v, y - q * v);
    }
    if (a < 0) return {-i128(a), -x, -y};
    return {a, x, y};
}

struct Congruence {
    int residue, modulus;
};
inline optional<Congruence> crt(const vector<pair<int, int>>& equations) {
    int x = 0, m = 1;
    for (auto [n, a] : equations) {
        if (n <= 0) throw invalid_argument("non-positive modulus");
        a %= n;
        if (a < 0) a += n;
        if (n > m) swap(a, x), swap(m, n);
        if (m % n == 0) {
            if (x % n != a) return nullopt;
            continue;
        }
        auto [d, u, v] = exgcd(m, n);
        int t = a - x, g = d;
        if (t % g) return nullopt;
        n /= g;
        if (i128(m) * n > LLONG_MAX) throw overflow_error("CRT period");
        int k = (t / g) * u % n;
        if (k < 0) k += n;
        x += m * k;
        m *= n;
    }
    return Congruence{x, m};
}

signed main() {
    auto ans = crt({{4, 1}, {6, 3}});
    assert(ans && ans->residue == 9 && ans->modulus == 12);
}
```

<a id="linear_algebra"></a>

## 线性代数

<a id="a185"></a>

### 07.01　矩阵乘法与快速幂

[`linear_algebra/matrix.hpp`](algo/linear_algebra/matrix.hpp) · 48 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　计算给定模数下的矩形矩阵乘积与方阵非负整数幂。
- **复杂度**　n×m 乘 m×p 时间 O((n+1)(p+1)+nmp+nm)，输出外空间 O(p+1)。方阵幂时间 O(n²+n³ log(k+1))，空间 O(n²)。
- **限制**　模数相同且为正 int，内维相等。允许完整 int 元素与 0 维。幂指数为 u64。
- **接口**　Matrix(n,m,mod)，a[i][j] 从 1 起，a&#42;b，a.pow(k)。
- **思路**　每个乘积写成带符号高半乘 2⁶⁴ 加无符号低半。两半分开累加，最后把低半进位并入高半再各取一次模。左项为零时跳过一整行。
- **推导**　内维至多 2⁶³−1。低半总和小于 2¹²⁷，高半的每项绝对值不超过 2⁶²，合并低半进位也在 i128 内。高半先取模再移回 64 位并加上最终低半，绝对值仍可用 i128 表示。
- **测试**　[linear_algebra](tests/linear_algebra.cpp) · [linear_algebra_extreme](tests/linear_algebra_extreme.cpp)

```cpp
struct Matrix {
    int rows, cols, mod;
    vector<vector<int>> a;
    Matrix(int n, int m, int p) : rows(n), cols(m), mod(p), a(n + 1, vector<int>(m + 1)) {
        assert(p > 0);
    }
    auto& operator[](int i) { return a[i]; }
    auto& operator[](int i) const { return a[i]; }
    Matrix operator*(const Matrix& b) const {
        assert(cols == b.rows && mod == b.mod);
        Matrix c(rows, b.cols, mod);
        // 低 64 位和带符号高半分别累加，内积结束再进位。
        vector<array<i128, 2>> s(b.cols + 1);
        for (int i = 1; i <= rows; ++i) {
            ranges::fill(s, array<i128, 2>{});
            for (int k = 1; k <= cols; ++k)
                if (a[i][k])
                    for (int j = 1; j <= b.cols; ++j) {
                        i128 z = i128(a[i][k]) * b[k][j];
                        s[j][0] += u64(z);
                        s[j][1] += z >> 64;
                    }
            for (int j = 1; j <= b.cols; ++j) {
                auto [lo, hi] = s[j];
                if (!lo && !hi) continue;
                i128 x = ((hi + (lo >> 64)) % mod * (i128(1) << 64) + u64(lo)) % mod;
                c[i][j] = x < 0 ? x + mod : x;
            }
        }
        return c;
    }
    Matrix pow(u64 k) const {
        assert(rows == cols);
        Matrix c(rows, rows, mod), b = *this;
        for (int i = 1; i <= rows; ++i) c[i][i] = 1 % mod;
        while (k) {
            if (k & 1) c = c * b;
            if (k >>= 1) b = b * b;
        }
        return c;
    }
};

signed main() {
    Matrix a(2, 2, 10007);
    a[1][1] = a[1][2] = a[2][1] = 1;
    cout << a.pow(10)[1][2];
}
```

<a id="a186"></a>

### 07.02　线性方程组的解

[`linear_algebra/solution.hpp`](algo/linear_algebra/solution.hpp) · 11 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统一表示实数与异或方程组的秩、可解性和特解。
- **复杂度**　访问 O(1)，存储 O(n)。
- **限制**　解向量从 1 起，第 0 项占位。
- **接口**　LinearSolution&lt;T&gt; 的 rank 为系数矩阵秩，x 为空表示无解，unique() 判断唯一解。
- **思路**　有解时将秩与未知量数比较，存在自由变量就有多个解。
- **测试**　[linear_algebra](tests/linear_algebra.cpp) · [linear_algebra_extreme](tests/linear_algebra_extreme.cpp)

```cpp
// 无解时 x 为空。有解时给出令自由变量为零的一组解，x[0] 占位。
template <class T> struct LinearSolution {
    int rank;
    optional<vector<T>> x;
    bool unique() const { return x && rank == ssize(*x) - 1; }
};

signed main() {
    LinearSolution<bool> s{0, vector<bool>(2)};
    cout << s.unique();
}
```

<a id="a187"></a>

### 07.03　实数高斯消元

[`linear_algebra/gauss.hpp`](algo/linear_algebra/gauss.hpp) · 52 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　处理矩形实系数方程组，返回秩及一组解。
- **复杂度**　m 行 n 元，时间 O(mn min(m,n)+mn+m+n)，含输入副本空间 O(mn+m+n)。
- **限制**　第 n+1 列为常数。eps 非负，缩放、消元和回代中间量须有限，秩按阈值估计。病态系统另验残差。
- **接口**　gauss(a,n,eps) 默认阈值 1e-12，返回 LinearSolution&lt;long double&gt;。
- **思路**　按行缩放、按列选绝对值最大主元。第零列先存乘过机器精度的舍入量级，参与消元后改放主元列号。只向下消，回代时自由变量置零。
- **推导**　先将误差量级乘机器精度，再与消元倍数的绝对值一起传播。若只在最后乘，两行巨大常数的量级和可能已是无穷，导致明显矛盾被接受。量级只是容差估计。
- **测试**　[linear_algebra](tests/linear_algebra.cpp) · [linear_algebra_extreme](tests/linear_algebra_extreme.cpp)

```cpp
// 无解时 x 为空。有解时给出令自由变量为零的一组解，x[0] 占位。
template <class T> struct LinearSolution {
    int rank;
    optional<vector<T>> x;
    bool unique() const { return x && rank == ssize(*x) - 1; }
};

inline LinearSolution<long double> gauss(vector<vector<long double>> a, int n,
                                         long double eps = 1e-12L) {
    int m = ssize(a) - 1, r = 0;
    for (int i = 1; i <= m; ++i) {
        auto& b = a[i];
        long double v = 0;
        for (int j = 1; j <= n; ++j) v = max(v, abs(b[j]));
        if (v)
            for (int j = 1; j <= n + 1; ++j) b[j] /= v;
        b[0] = abs(b[n + 1]) * numeric_limits<long double>::epsilon();
    }
    for (int j = 1; j <= n && r < m; ++j) {
        int p = r + 1;
        for (int i = p + 1; i <= m; ++i)
            if (abs(a[i][j]) > abs(a[p][j])) p = i;
        if (abs(a[p][j]) <= eps) continue;
        swap(a[++r], a[p]);
        auto& u = a[r];
        for (int i = r + 1; i <= m; ++i)
            if (a[i][j]) {
                auto& b = a[i];
                long double t = b[j] / u[j];
                b[0] += abs(t) * u[0];
                for (int k = j + 1; k <= n + 1; ++k) b[k] -= t * u[k];
            }
        // 这一行的误差量级已传完，零号位改记主元列。
        u[0] = j;
    }
    long double err = 4 * (r + 1);
    for (int i = r + 1; i <= m; ++i)
        if (abs(a[i][n + 1]) > eps + err * a[i][0]) return {r, nullopt};
    vector<long double> x(n + 1);
    for (int i = r; i; --i) {
        auto& b = a[i];
        int j = b[0];
        for (int k = j + 1; k <= n; ++k) b[n + 1] -= b[k] * x[k];
        x[j] = b[n + 1] / b[j];
    }
    return {r, move(x)};
}

signed main() {
    auto s = gauss({{}, {0, 1, 2, 5}, {0, 1, -1, 2}}, 2);
    assert(s.unique() && abs((*s.x)[1] - 3) < 1e-10L);
}
```

<a id="a188"></a>

### 07.04　异或方程组消元

[`linear_algebra/xor_gauss.hpp`](algo/linear_algebra/xor_gauss.hpp) · 48 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求二元域上方程组的秩和解，区分无解、唯一解及多解。
- **复杂度**　m 行 n 元，每行 W 个字，时间 O(mn+m min(m,n) W+(m+1)W+n)，含输入副本空间 O((m+1)W+n)。
- **限制**　行号从 1 起，各行等宽且至少 n+1 位，常数存第 0 位，系数存第 1 到 n 位。用 GNU libstdc++ 的 bitset 或本书 DynamicBitset，额外高位不参与解。
- **接口**　xor_gauss(rows,n) 返回 LinearSolution&lt;bool&gt;，多解时自由变量为零。
- **思路**　每行只看下一个非零位。已有主元就异或，否则直接登记。零行矛盾时仍求完秩。回代把常数和已知解位一起做奇偶内积。
- **推导**　新行沿首个非零系数递增地消去已有主元。回代时 y[0]=1，自由变量保持零，当前主元的系数与未处理的低位都不贡献，因此与 y 的交集奇偶性就是主元解。
- **测试**　[linear_algebra](tests/linear_algebra.cpp) · [linear_algebra_extreme](tests/linear_algebra_extreme.cpp)

```cpp
// 无解时 x 为空。有解时给出令自由变量为零的一组解，x[0] 占位。
template <class T> struct LinearSolution {
    int rank;
    optional<vector<T>> x;
    bool unique() const { return x && rank == ssize(*x) - 1; }
};

template <class Row> LinearSolution<bool> xor_gauss(vector<Row> a, int n) {
    int m = ssize(a) - 1, r = 0;
    vector<int> p(n + 1);
    bool ok = true;
    for (int i = 1; i <= m; ++i) {
        assert(ssize(a[i]) > n);
        int j = 0;
        while (true) {
            if constexpr (requires { a[i]._Find_next(j); })
                j = a[i]._Find_next(j);
            else
                j = a[i].find_next(j);
            if (j > n || !p[j]) break;
            a[i] ^= a[p[j]];
        }
        if (j <= n)
            p[j] = i, ++r;
        else if (a[i][0])
            ok = false;
    }
    if (!ok) return {r, nullopt};
    vector<bool> x(n + 1);
    if (r) {
        // 常数在 0 位。与已知解位做内积，恰好给出待解主元。
        auto y = a[1];
        y.reset().set(0);
        for (int j = n; j; --j)
            if (p[j]) {
                x[j] = (a[p[j]] & y).count() & 1;
                y.set(j, x[j]);
            }
    }
    return {r, move(x)};
}

signed main() {
    vector<bitset<2>> a(2);
    a[1].set();
    auto s = xor_gauss(a, 1);
    assert(s.unique() && (*s.x)[1]);
}
```

<a id="a189"></a>

### 07.05　任意模数的行列式

[`linear_algebra/determinant.hpp`](algo/linear_algebra/determinant.hpp) · 34 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　计算整数方阵行列式对正整数取模的结果。
- **复杂度**　时间 O(n³+n² log(mod+1))，含输入副本空间 O(n²)，额外 O(n)。
- **限制**　一基方阵，任意 int 元素，任意正 int 模。空行列式为 1 对模数取余。
- **接口**　determinant(a,mod) 返回最小非负余数。
- **思路**　逐行送入三角阵，用暂存行除已有主元，余数非零才交换。行尾保留大余数，负时补足模数整倍数，只在进入当前列和写回时取模。
- **推导**　每次有非零余数才换入更小主元。若余数大于主元一半，再除一次余数就会小于一半。对整列累计只有 O(log(mod+1)) 次这样的换行，另有每个下行一次结束步。
- **测试**　[linear_algebra](tests/linear_algebra.cpp) · [linear_algebra_extreme](tests/linear_algebra_extreme.cpp)

```cpp
inline int determinant(vector<vector<int>> a, int mod) {
    assert(mod > 0);
    int n = ssize(a) - 1;
    i128 det = 1 % mod;
    // limit 是不小于 mod² 的模数倍数，单次扣减后至多补一次。
    i128 limit = (i128(1) << 126) / mod * mod;
    vector<i128> v(n + 1);
    for (int j = 1; j <= n; ++j) {
        for (int k = 1; k <= n; ++k) v[k] = limit + a[j][k];
        for (int i = 1; i < j; ++i) {
            v[i] %= mod;
            while (v[i]) {
                if (a[i][i]) {
                    i128 q = v[i] / a[i][i];
                    for (int k = i + 1; k <= n; ++k) {
                        v[k] -= q * a[i][k];
                        v[k] += (v[k] >> 127) & limit;
                    }
                    if (!(v[i] %= a[i][i])) break;
                }
                // 主元变小才交换，之前保留暂存行的非负大余数。
                for (int k = i; k <= n; ++k) v[k] = exchange(a[i][k], v[k] % mod);
                det = -det;
            }
        }
        for (int k = j; k <= n; ++k) a[j][k] = v[k] % mod;
    }
    for (int i = 1; i <= n; ++i) det = det * a[i][i] % mod;
    return det < 0 ? det + mod : det;
}

signed main() {
    cout << determinant({{}, {0, 1, 2}, {0, 3, 4}}, 6);
}
```

<a id="a190"></a>

### 07.06　64 位异或线性基

[`linear_algebra/xor_basis.hpp`](algo/linear_algebra/xor_basis.hpp) · 44 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　判断能否表示指定值，求极值及第 k 小的不同异或值。
- **复杂度**　插入、成员与最大值 O(1+r)，r 为秩。第 k 个值 O(1+popcount(k′))，k′ 为计入零后的零基序号。空间 O(64)。
- **限制**　数据使用 u64，k 从 1 起并用 u128 覆盖满秩。contains 与 max_xor 允许空集。
- **接口**　XorBasis 提供 insert、contains、max_xor(seed)、min_xor()、kth(k,allow_empty)。后两者默认要求非空子集，无解返回空值。
- **思路**　按主元从低到高紧存最简行。插入时右移更高行，顺带消去新主元。按系数的二进制序就能从小到大枚举，相关时非空子集也能取零。
- **推导**　每个主元位只在自己的行中出现，最高不同系数恰好决定两个异或值的大小。不要直接排序未经回消的行。64 个独立位且允许空集时，第 2⁶⁴ 项的序号要用 u128。
- **测试**　[linear_algebra_span](tests/linear_algebra_span.cpp) · [linear_algebra_xor](tests/linear_algebra_xor.cpp)

```cpp
struct XorBasis {
    array<u64, 64> row{};
    int rank = 0;
    bool dependent = false;
    u64 reduce(u64 x) const {
        if (rank == 64) return 0;
        for (int i = 0; i < rank; ++i) x = min(x, x ^ row[i]);
        return x;
    }
    bool insert(u64 x) {
        x = reduce(x);
        if (!x) {
            dependent = true;
            return false;
        }
        // 主元从低到高，每个主元位只在自己那行是 1。
        int i = rank++;
        while (i && row[i - 1] > x) {
            u64 y = row[--i];
            row[i + 1] = min(y, y ^ x);
        }
        row[i] = x;
        return true;
    }
    bool contains(u64 x) const { return !reduce(x); }
    u64 max_xor(u64 seed = 0) const { return ~reduce(~seed); }
    optional<u64> min_xor() const { return kth(1); }
    optional<u64> kth(u128 k, bool allow_empty = false) const {
        if (!k) return nullopt;
        k -= allow_empty || dependent;
        if (k >> rank) return nullopt;
        if (rank == 64) return u64(k);
        u64 x = 0;
        for (u64 z = k; z; z &= z - 1) x ^= row[countr_zero(z)];
        return x;
    }
};

signed main() {
    XorBasis b;
    b.insert(3);
    b.insert(5);
    auto x = b.kth(2);
}
```

<a id="a191"></a>

### 07.07　图上最大异或和

[`linear_algebra/xor_walk.hpp`](algo/linear_algebra/xor_walk.hpp) · 42 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　计算无向图两点间可重复走边的最大异或和。
- **复杂度**　均摊时间 O((n+m)α(n)+64m)，额外空间 O(n+64)，递归深度 O(log(n+1))。
- **限制**　无向带权边 (u,v,w)，允许重边和自环，权值为 u64。
- **接口**　max_xor_walk(n,edges,s,t) 不可达返回空值，s=t 允许空游走。
- **思路**　异或势并查集选生成森林。全图连通可停第一遍，第二遍只把源所在连通块的每条边与树路组成的环送入单向消元。
- **推导**　任意两条同端点走法的异或差可以分解成环。反过来，在无向连通块内可往返走到任一环，往返边各出现两次，贡献抵消。因此能自由叠加生成树基本环的异或和。
- **测试**　[linear_algebra_span](tests/linear_algebra_span.cpp) · [linear_algebra_xor](tests/linear_algebra_xor.cpp)
- **整题**　[linear_algebra_walk](examples/linear_algebra_walk.cpp)

```cpp
inline optional<u64> max_xor_walk(int n, const vector<tuple<int, int, u64>>& edges,
                                  int source, int target) {
    vector<int> p(n + 1, -1);
    vector<u64> d(n + 1);
    auto find = [&](auto&& self, int u) -> int {
        if (p[u] < 0) return u;
        int v = p[u];
        p[u] = self(self, v);
        d[u] ^= d[v];
        return p[u];
    };
    for (auto [u, v, w] : edges) {
        int a = find(find, u), b = find(find, v);
        if (a == b) continue;
        if (p[a] > p[b]) swap(a, b);
        p[a] += p[b];
        p[b] = a;
        d[b] = d[u] ^ d[v] ^ w;
        if (p[a] == -n) break;
    }
    int s = find(find, source);
    if (find(find, target) != s) return nullopt;
    for (int u = 1; u <= n; ++u) find(find, u);
    p[s] = s;
    // 树边给出零，额外的边给出基本环。只收源所在块。
    vector<u64> row;
    for (auto [u, v, w] : edges)
        if (p[u] == s) {
            u64 x = d[u] ^ d[v] ^ w;
            if (!x) continue;
            for (u64 y : row) x = min(x, x ^ y);
            if (x) row.push_back(x);
            if (row.size() == 64) return ~0ULL;
        }
    u64 ans = d[source] ^ d[target];
    for (u64 x : row) ans = max(ans, ans ^ x);
    return ans;
}

signed main() {
    auto x = max_xor_walk(2, {{1, 2, 3}, {1, 1, 4}}, 1, 2);
}
```

<a id="a192"></a>

### 07.08　区间线性基

[`linear_algebra/range_xor.hpp`](algo/linear_algebra/range_xor.hpp) · 43 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　离线查询数组闭区间中子集的最大异或和。
- **复杂度**　离线时间 O(64(n+q))，含答案空间 O(n+q+64)。
- **限制**　从 1 开始的 u64 数组，询问列表无占位，允许空集。
- **接口**　range_xor_max(a,queries) 按原询问次序返回。
- **思路**　询问按右端挂链，答案槽暂放下一问编号。每个主元保留较新行。若某段取到前缀的按位或，包含这段且上界没变的询问可直接复用。
- **推导**　一行的时间戳是参与它的最早位置。换出较旧行再异或，对每个左端都保持可用行的张成空间。按连续四个右端共用未来最小左端，只会少删几行。按位或是上界，3 和 5 的最大异或值只有 6。
- **测试**　[linear_algebra_span](tests/linear_algebra_span.cpp) · [linear_algebra_xor](tests/linear_algebra_xor.cpp)
- **整题**　[linear_algebra_range](examples/linear_algebra_range.cpp)

```cpp
inline vector<u64> range_xor_max(const vector<u64>& a,
                                 const vector<pair<int, int>>& queries) {
    vector<int> head(a.size()), left(a.size() / 4 + 1, ssize(a));
    vector<u64> ans(queries.size());
    for (int i = 0; i < ssize(queries); ++i) {
        auto [l, r] = queries[i];
        ans[i] = exchange(head[r], i + 1);
        left[r / 4] = min(left[r / 4], l);
    }
    // 四个右端共用下界。只丢掉此后所有询问都不可能用的旧行。
    for (int r = ssize(left) - 1; r > 0; --r) left[r - 1] = min(left[r - 1], left[r]);
    array<pair<u64, int>, 64> row{};
    int first = 0;
    u64 all = 0;
    for (int r = 1; r < ssize(a); ++r) {
        // first 见证某段已取到全部置位，添加新位才使该见证失效。
        if ((a[r] | all) != all) first = 0;
        all |= a[r];
        pair z{a[r], r};
        while (z.first && z.second >= left[r / 4]) {
            auto& y = row[bit_width(z.first) - 1];
            if (y.second < z.second) swap(y, z);
            z.first ^= y.first;
        }
        for (int i = head[r]; i;) {
            int j = i - 1, l = queries[j].first;
            i = ans[j];
            u64 x = all;
            if (l > first) {
                x = 0;
                for (auto [y, t] : views::reverse(row))
                    if (t >= l) x = max(x, x ^ y);
                if (x == all) first = l;
            }
            ans[j] = x;
        }
    }
    return ans;
}

signed main() {
    auto ans = range_xor_max({0, 1, 2, 4}, {{2, 3}});
}
```

<a id="a193"></a>

### 07.09　多字异或线性基

[`linear_algebra/wide_xor_basis.hpp`](algo/linear_algebra/wide_xor_basis.hpp) · 39 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　对超过 64 位的二进制向量求最大异或值。
- **复杂度**　r 为秩，S 为各行保留字数之和。单次 O(1+W+S)，含工作行空间 O(1+W+r+S)。
- **限制**　位宽 B 非负。每个向量给 W=ceil(B/64) 个 u64，低位字在前。多余高位会清零，字数不符抛 invalid_argument。
- **接口**　WideXorBasis(bits)，insert(x) 返回是否增秩，max_xor() 返回同样格式的字数组。
- **思路**　每行截到最高非零字。按插入顺序比较最高字异或前后大小。最大化等价于从全一开始最小化，最后逐字取反。
- **推导**　更晚的行在先前各主元位都为零。若一行的主元比之前的高，它也无法改动之前已确定的主元。非主元位只受更高主元决定，故按插入次序贪心仍得到极值。
- **测试**　[linear_algebra_span](tests/linear_algebra_span.cpp) · [linear_algebra_xor](tests/linear_algebra_xor.cpp)

```cpp
struct WideXorBasis {
    int bits, words, rank = 0;
    vector<vector<u64>> row;
    explicit WideXorBasis(int bits) : bits(bits), words(bits / 64 + (bits % 64 != 0)) {
        if (bits < 0) throw invalid_argument("basis width");
    }
    // 新行所有旧主元位都为零，按插入序贪心即可。
    void reduce(vector<u64>& x) const {
        for (auto& y : row) {
            int i = ssize(y) - 1;
            if ((x[i] ^ y[i]) < x[i])
                for (int k = 0; k <= i; ++k) x[k] ^= y[k];
        }
    }
    bool insert(vector<u64> x) {
        if (ssize(x) != words) throw invalid_argument("basis width");
        if (rank == bits) return false;
        if (bits % 64) x.back() &= (1ULL << (bits % 64)) - 1;
        reduce(x);
        while (!x.empty() && !x.back()) x.pop_back();
        if (x.empty()) return false;
        row.emplace_back(x.begin(), x.end());
        ++rank;
        return true;
    }
    vector<u64> max_xor() const {
        vector<u64> x(words, ~0ULL);
        reduce(x);
        for (auto& w : x) w = ~w;
        return x;
    }
};

signed main() {
    WideXorBasis b(128);
    vector<u64> x{0, 1ULL << 35};
    b.insert(x);
    auto y = b.max_xor();
}
```

<a id="misc"></a>

## 杂项

<a id="a194"></a>

### 08.01　区间第 k 小

[`misc/kth_smallest.hpp`](algo/misc/kth_smallest.hpp) · 25 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　在数组子区间选择元素，不要求整体有序。
- **复杂度**　64 位整数上最坏 O(m)，m 为区间长度。原地，样本排序至多 255 项，额外空间 O(1)。
- **限制**　1 起闭区间，k 是段内从 1 起算的秩。仅重排合法区间，左右分别不大于、不小于返回值。
- **接口**　kth_smallest(a,l,r,k) 返回第 k 小，非法返回空且不改数组。
- **思路**　先试三次等距取样，按目标秩向中间偏移。此后用真均值向零取整三分，丢掉等值组，保留侧的数对距离和每次至少减半。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)

```cpp
inline optional<int> kth_smallest(vector<int>& a, int l, int r, int k) {
    if (l < 1 || l > r || r >= ssize(a) || k < 1 || k > r - l + 1) return nullopt;
    auto p = a.begin() + l, q = a.begin() + r + 1, m = p + (k - 1);
    for (int t = 0;; ++t) {
        int n = q - p, x;
        if (t < 3 && n >= 128) {
            int d = n / 128, s = n / d, j = (m - p) / d;
            for (int i = 0; i < s; i++) iter_swap(p + i, p + i * d + d / 2);
            sort(p, p + s);
            x = p[j + (j < s / 2 ? 4 : -4)];
        } else
            x = accumulate(p, q, i128(0)) / n;
        auto u = p;
        for (auto i = p; i != q; u += *u < x) iter_swap(i++, u);
        if (m < u)
            q = u;
        else if ((p = partition(u, q, [&](int z) { return z == x; })) > m)
            return x;
    }
}

signed main() {
    vector<int> a{0, 5, 3, 2};
    auto x = kth_smallest(a, 2, 3, 1);
}
```

<a id="a195"></a>

### 08.02　均值分治与逆序对

[`misc/inversions.hpp`](algo/misc/inversions.hpp) · 41 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求严格逆序对个数并排序。
- **复杂度**　最坏 O(64n)，辅助 n 个整数，沿一条路径至多划分 111 次。
- **限制**　数组从 1 开始，写回升序。严格逆序对总数须在有符号 64 位内。
- **接口**　count_inversions(a) 返回逆序对数。
- **思路**　反转非升前缀并限量插排，结算已消去的逆序。以均值下整为界稳定分组，每个低项与此前的高项构成逆序。每个子组的数对距离总和减半。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)

```cpp
inline int count_inversions(vector<int>& a) {
    int n = ssize(a) - 1, ans = 0;
    if (n < 2) return 0;
    auto b = make_unique_for_overwrite<int[]>(n);
    auto solve = [&](auto&& self, int* x, int n) -> void {
        int i = 1;
        for (int p = 0; i < n && x[i] <= x[i - 1]; i++) {
            if (x[i] < x[i - 1]) p = i;
            ans += p;
        }
        reverse(x, x + i);
        int start = ans;
        for (; i < n && (n <= 48 || ans - start <= n / 32); ++i) {
            int v = x[i], j = i;
            while (j && x[j - 1] > v) x[j] = x[j - 1], --j;
            x[j] = v;
            ans += i - j;
        }
        if (i >= n) return;
        // 先把有符号数整体平移到非负区间，整除就是下取整。
        int cut = accumulate(x, x + n, i128(n) << 63) / n + LLONG_MIN;
        int p = 0;
        for (int i = 0; i < n; ++i) {
            int v = x[i], z = v <= cut;
            // 两边都写下一格，只推进实际所属的一边。
            x[p] = b[i - p] = v;
            ans += z * (i - p);
            p += z;
        }
        copy_n(b.get(), n - p, x + p);
        self(self, x, p);
        self(self, x + p, n - p);
    };
    solve(solve, a.data() + 1, n);
    return ans;
}

signed main() {
    vector<int> a{0, 2, 2, 1};
    cout << count_inversions(a);
}
```

<a id="a196"></a>

### 08.03　恰选 k 项的分数规划

[`misc/fractional.hpp`](algo/misc/fractional.hpp) · 25 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　最大化恰好 k 项的分子和与分母和之比。
- **复杂度**　M 为最大绝对值。平均 O(n log(kM+1))，GNU 选择最坏再乘 O(log(n+1))，额外 O(n)。
- **限制**　输入是 n 个整数对，无占位。分母为正，1≤k≤n。按值接收，外部传普通变量不会改动原表。
- **接口**　max_ratio(a,k) 用整数选出最优比值，返回 long double 近似值。
- **思路**　取当前 k 项和 p、q，按 qx−py 选前 k 大，平分时取较小分母。宽乘积的高部和低 63 位分开比较，直到两个和不变。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)

```cpp
// 恰选 k 项，分母均为正。乘积分成带符号高部和低 63 位比较。
inline long double max_ratio(vector<pair<int, int>> a, int k) {
    assert(1 <= k && k <= ssize(a));
    for (auto [x, y] : a) assert(y > 0);
    auto mul = [](i128 x, i128 y) {
        i128 z = (x & LLONG_MAX) * y;
        return pair{(x >> 63) * y + (z >> 63), u64(z) & LLONG_MAX};
    };
    for (i128 p = 0, q = 0;;) {
        i128 u = 0, v = 0;
        for (int i = 0; i < k; i++) u += a[i].first, v += a[i].second;
        if ((p == u && q == v) || k == ssize(a)) return (long double)u / v;
        p = u, q = v;
        bool small = q <= LLONG_MAX && abs(p) <= LLONG_MAX;
        nth_element(a.begin(), a.begin() + k - 1, a.end(), [&](auto x, auto y) {
            i128 dx = i128(x.first) - y.first, dy = i128(x.second) - y.second;
            auto d = small ? q * dx <=> p * dy : mul(q, dx) <=> mul(p, dy);
            return d == 0 ? x.second < y.second : d > 0;
        });
    }
}

signed main() {
    auto v = max_ratio({{1, 2}, {4, 3}}, 1);
}
```

<a id="a197"></a>

### 08.04　根式费用的最小比值路线

[`misc/ratio_route.hpp`](algo/misc/ratio_route.hpp) · 42 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　从 0 按编号递增走到 n，最小化路费之和与收益之和的比值。边 j 到 i 花费 √&#124;x[i]−x[j]−L&#124;，到 i 收益 b[i]。
- **复杂度**　每轮 O(n²)，最多 256 轮，额外 O(n)。
- **限制**　两数组长 n+1，n≥1。x[0] 是起点坐标，b[0] 不用，b[1..n] 为正。普通二进制最近舍入，u 为半个 long double 相对间距，(n+1)u≤1/2048。零最优返回零，极近解不保证精确区分。
- **接口**　min_ratio_route(x,b,L) 返回近似最小比值和停靠点编号，含终点，不含 0。
- **思路**　从直达上界向下调整试价，以费用减试价乘收益做 DP。前缀最小值与坐标上界可截断倒扫，回溯用原成本重算比值。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)
- **整题**　[misc_fractional](examples/misc_fractional.cpp)

```cpp
// 从 0 走到 n，站点收益为正。按回算比值更新，向下调整试价以防抵消。
inline pair<long double, vector<int>> min_ratio_route(const vector<int>& x,
                                                      const vector<int>& b, int len) {
    int n = ssize(x) - 1;
    assert(n > 0 && x.size() == b.size());
    vector<long double> f(n + 1), low(n + 1);
    auto cost = [&](int j, int i) { return sqrtl(abs((i128)x[i] - x[j] - len)); };
    auto high = x;
    for (int j = 1; j < n; j++) high[j] = max(high[j - 1], high[j]);
    long double best = cost(0, n) / b[n];
    vector<int> path{n}, v, pre(n + 1);
    for (int step = 0; step < 256 && best > 0; step++) {
        auto price = best * (1 - 8.L * (n + 1) * LDBL_EPSILON);
        for (int i = 1; i <= n; ++i) {
            f[i] = INFINITY;
            for (int j = i - 1; j >= 0 && low[j] < f[i]; --j) {
                if (f[j] >= f[i]) continue;
                long double c = cost(j, i);
                if (x[j] == high[j] && (i128)x[j] + len <= x[i] && low[j] + c >= f[i])
                    break;
                auto s = f[j] + c;
                if (s < f[i]) f[i] = s, pre[i] = j;
            }
            f[i] -= price * b[i];
            low[i] = min(low[i - 1], f[i]);
        }
        long double sum = 0;
        i128 gain = 0;
        v.clear();
        for (int i = n; i; i = pre[i])
            sum += cost(pre[i], i), gain += b[i], v.push_back(i);
        if (sum / gain >= best) break;
        best = sum / gain;
        path.swap(v);
    }
    ranges::reverse(path);
    return {best, move(path)};
}

signed main() {
    auto [v, path] = min_ratio_route({0, 2, 4}, {0, 1, 3}, 2);
}
```

<a id="a198"></a>

### 08.05　黄金分割求实数峰值

[`misc/ternary_search.hpp`](algo/misc/ternary_search.hpp) · 17 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求闭区间上单峰函数的一个极大点。
- **复杂度**　至多 138 次求值，额外空间 O(1)。
- **限制**　有限实数 l ≤ r，最优平台两侧严格单调，函数值可赋值。精度取决于初始尺度和浮点舍入。
- **接口**　argmax_real(l,r,f) 返回近似最优的自变量。
- **思路**　黄金比例 p 满足 p²=1−p。缩短后一个分点正好保留，每轮只求一个新值。分点重合时提前结束。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)

```cpp
inline long double argmax_real(long double l, long double r, auto f) {
    const long double p = (sqrtl(5) - 1) / 2;
    long double x = lerp(l, r, 1 - p), y = lerp(l, r, p);
    auto a = f(x), b = f(y);
    for (int it = 0; it < 136 && x < y; ++it) {
        if (a < b)
            l = x, x = y, a = b, b = f(y = lerp(l, r, p));
        else
            r = y, y = x, b = a, a = f(x = lerp(l, r, 1 - p));
    }
    return midpoint(l, r);
}

signed main() {
    auto x = argmax_real(-5, 7, [](long double x) { return -x * x; });
    assert(abs(x) < 1e-10L);
}
```

<a id="a199"></a>

### 08.06　斐波那契搜索求整数谷底

[`misc/argmin_int.hpp`](algo/misc/argmin_int.hpp) · 26 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　返回整数闭区间内使函数最小的最左自变量。
- **复杂度**　O(log(r−l+2))，全有符号 64 位域至多 92 次求值，空间 O(1)。
- **限制**　l ≤ r。最小平台外先严格减再严格增。函数值支持小于比较和移动赋值，不能依赖调用次序。
- **接口**　argmin_int(l,r,f)，单点直接返回，其余各点至多调用一次。
- **思路**　扩为虚开区间，保留点两侧距离是相邻斐波那契数。只求它的对称点，失利的一端成为新边界，平局保留左点。
- **推导**　有符号 a,b 同号，更新前的 &#124;a&#124; 是下一步距离。更新后变为 &#124;b−a&#124; 和 &#124;a&#124;。若新点胜则方向不变，否则反向。只会越过真实右端，不查虚点。初始 &#124;b&#124; 最大为第 92 个斐波那契数，先算 b−1 再加 l。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)

```cpp
inline int argmin_int(int l, int r, auto f) {
    if (l == r) return l;
    // 缓存点 m 距两虚边界为 b 和 a+b，另一探针离它 a 步。
    int a = 1, b = 1;
    while (i128(b) * 2 + a <= i128(r) - l + 1) a = exchange(b, a + b);
    int m = l + (b - 1);
    auto v = f(m);
    while (a) {
        b = exchange(a, b - a);
        if (i128(m) + b <= r) {
            auto t = f(m + b);
            if (b > 0 ? t < v : !(v < t)) {
                m += b, v = std::move(t);
                continue;
            }
        }
        // 探针落败或越界，下一步反向。
        a = -a, b = -b;
    }
    return m;
}

signed main() {
    auto x = argmin_int(-10, 10, [](int x) { return x * x; });
    assert(x == 0);
}
```

<a id="a200"></a>

### 08.07　折半归并与子集计数

[`misc/subset_count.hpp`](algo/misc/subset_count.hpp) · 52 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　求元素和不超过给定上限的子集数量。
- **复杂度**　最坏时间和额外空间 O(2^(n/2))。相同权值和相同子集和越多，表越小。
- **限制**　数组从 1 起，含空集，允许负值。n≤62 保证计数可表示。限 256 MiB 时通常控制在 47 项内，更多项先估不同和值数。
- **接口**　count_subsets_leq(a,limit) 返回子集和不超过 limit 的方案数，保留输入。
- **思路**　负数反选，取较小的严格界，零项最后倍增。最大四项单独枚举，其余同权整组分给较短表。逆向归并同和计数，最后双指针配对。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)
- **整题**　[misc_subset](examples/misc_subset.cpp)

```cpp
inline int count_subsets_leq(const vector<int>& a, int limit) {
    int n = max<int>(0, ssize(a) - 1);
    assert(n < 63);
    i128 lo = i128(limit) + 1, hi = -i128(limit), prev = 0;
    vector<i128> v;
    for (auto w : a | views::drop(1)) {
        i128 x = abs((i128)w);
        (w < 0 ? lo : hi) += x;
        if (x) v.push_back(x);
    }
    i128 t = min(lo, hi);
    ranges::sort(v);
    int m = v.size();
    vector<i128> h{t};
    for (int i = 0; i < 4 && !v.empty(); i++) {
        for (int j = h.size(); j--;) h.push_back(h[j] - v.back());
        v.pop_back();
    }
    // 正权同和子集构成反链，方案数至多 C(62,31) < 2^59。
    constexpr int mask = (1LL << 59) - 1;
    vector<i128> b{1}, c{1};
    i128 cap = t * (1LL << 59);
    for (auto x : v) {
        if (x >= t) break;
        if (exchange(prev, x) != x && b.size() > c.size()) b.swap(c);
        x <<= 59;
        int i = b.size(), j = ranges::lower_bound(b, cap - x) - b.begin(), k = i + j;
        b.resize(k);
        while (j) {
            auto y = b[--j] + x;
            while (b[i - 1] > (y | mask)) b[--k] = b[--i];
            if ((b[i - 1] ^ y) <= mask) y += b[--i] & mask;
            b[--k] = y;
        }
        b.erase(b.begin() + i, b.begin() + k);
    }
    int ans = 0;
    for (auto r : h) {
        int j = 0, sum = 0;
        cap = r * (1LL << 59);
        for (auto x : b | views::reverse) {
            while (j < ssize(c) && c[j] < cap - x) sum += c[j++] & mask;
            ans += sum * (x & mask);
        }
    }
    ans <<= n - m;
    return lo <= hi ? ans : (1LL << n) - ans;
}

signed main() {
    cout << count_subsets_leq({0, 2, -1, 4}, 3);
}
```

<a id="a201"></a>

### 08.08　闭区间合并

[`misc/merge_intervals.hpp`](algo/misc/merge_intervals.hpp) · 23 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　将相交区间归并为互不相交的有序列表。
- **复杂度**　正序、逆序或压缩后有序时 O(n)，其余 O(n+m log(m+1))，m 是压缩后段数。按值存输入 O(n)，排序栈 O(log(m+1))。
- **限制**　列表无占位。每项满足 l&lt;=r，端点相同会合并，仅整数相邻则不合并。
- **接口**　merge_intervals(a) 返回有序结果。按值传入，原表不用时可传 move(a)。
- **思路**　在原数组前部维护栈，新段和栈顶相交就合并并弹栈。若留下的段有序即完成。否则只排序剩余段，再扫一遍。
- **推导**　压栈前反复合并，故相邻的栈项必不相交。有序时这也保证任意两项不相交。乱序时相邻不相交仍可能漏掉远处的覆盖，必须排序后重扫。第二趟按左端有序，不会再递归。
- **测试**　[misc](tests/misc.cpp) · [misc_search](tests/misc_search.cpp)

```cpp
inline vector<pair<int, int>> merge_intervals(vector<pair<int, int>> a) {
    // 先把相邻且相交的闭区间反复合并，剩下的相邻两段必不相交。
    int k = 0;
    for (auto [l, r] : a) {
        while (k && a[k - 1].second >= l && a[k - 1].first <= r) {
            auto [x, y] = a[--k];
            l = min(l, x), r = max(r, y);
        }
        a[k++] = {l, r};
    }
    a.resize(k);
    if (ranges::is_sorted(a)) return a;
    if (ranges::is_sorted(a | views::reverse)) {
        ranges::reverse(a);
        return a;
    }
    ranges::sort(a, {}, [](auto p) { return p.first; });
    return merge_intervals(move(a));
}

signed main() {
    auto merged = merge_intervals({{-4, 0}, {0, 6}});
}
```

<a id="a202"></a>

### 08.09　有符号 128 位输出

[`misc/int128.hpp`](algo/misc/int128.hpp) · 15 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　将 i128 转为十进制字符串。
- **复杂度**　d 位数字，时间和空间 O(d)。
- **限制**　完整 i128 含最小负数，只对 64 位整数调用 to_chars。
- **接口**　to_decimal(x) 返回字符串。
- **思路**　用 10 的 18 次幂拆低段，补前导 1 后倒着填定长块。最高段保留符号，复制到低段前面。
- **测试**　[math](tests/math.cpp) · [misc_streams](tests/misc_streams.cpp)
- **整题**　[data_structure_beats](examples/data_structure_beats.cpp) · [data_structure_cards](examples/data_structure_cards.cpp) · [data_structure_dot](examples/data_structure_dot.cpp) · [data_structure_history](examples/data_structure_history.cpp) · [data_structure_powers](examples/data_structure_powers.cpp) · [data_structure_subarray_minimum](examples/data_structure_subarray_minimum.cpp) · [data_structure_suffix_cover](examples/data_structure_suffix_cover.cpp) · [data_structure_width](examples/data_structure_width.cpp) · [dp_choose](examples/dp_choose.cpp) · [dp_layout](examples/dp_layout.cpp) · [dp_reroot](examples/dp_reroot.cpp) · [dp_schedule](examples/dp_schedule.cpp) · [graph_assignment](examples/graph_assignment.cpp) · [graph_balanced](examples/graph_balanced.cpp) · [graph_cactus](examples/graph_cactus.cpp) · [graph_candies](examples/graph_candies.cpp) · [graph_residues](examples/graph_residues.cpp) · [graph_shortest_tree](examples/graph_shortest_tree.cpp) · [math_diophantine](examples/math_diophantine.cpp) · [offline_product](examples/offline_product.cpp) · [string_borders](examples/string_borders.cpp) · [string_subtree](examples/string_subtree.cpp) · [tree_cut](examples/tree_cut.cpp) · [tree_mst](examples/tree_mst.cpp)

```cpp
inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

signed main() {
    cout << to_decimal(static_cast<i128>(LLONG_MAX) * 3);
}
```

<a id="a203"></a>

### 08.10　缓冲整数读写

[`misc/fast_io.hpp`](algo/misc/fast_io.hpp) · 48 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　批量读取与写入十进制有符号整数。
- **复杂度**　时间与字节数成正比，两个 64 KiB 缓冲。
- **限制**　非交互，字节 0 至 32 分隔。EOF、坏格式或溢出返回 false，不改目标并跳完坏字段。勿混用其他缓冲。要检测写失败，须检查 write 和最后一次 flush 的返回值。
- **接口**　FastIo io(in,out) 默认标准流。read(x)，write(x,end) 默认换行，end=0 不追加。flush()，析构也会刷新。
- **思路**　get 分开无符号字节与 EOF。逐位累加前只查是否超过 LLONG_MAX/10，最后按符号核对上限。输出给最长整数和分隔符一起留位。
- **测试**　[misc_io](tests/misc_io.cpp) · [misc_streams](tests/misc_streams.cpp)

```cpp
struct FastIo {
    static constexpr int capacity = 1LL << 16;
    FILE *in, *out;
    unsigned char input[capacity];
    char output[capacity];
    int pos = 0, len = 0, used = 0;
    explicit FastIo(FILE* in = stdin, FILE* out = stdout) : in(in), out(out) {}
    // 不可复制未刷新的输出缓冲。
    FastIo(FastIo&&) = delete;
    ~FastIo() { flush(); }
    int get() {
        if (pos == len) pos = 0, len = fread(input, 1, capacity, in);
        return pos == len ? EOF : input[pos++];
    }
    bool read(int& x) {
        int c = get();
        while (c != EOF && c <= ' ') c = get();
        bool neg = c == '-';
        if (neg || c == '+') c = get();
        u64 v = c - '0';
        // 最多多读到 9223372036854775809，仍在无符号范围。
        if (v < 10)
            while ((u64)((c = get()) - '0') < 10 && v <= LLONG_MAX / 10)
                v = v * 10 + c - '0';
        if (c > ' ' || v > u64(LLONG_MAX) + neg) {
            while (c > ' ') c = get();
            return false;
        }
        x = neg ? -v : v;
        return true;
    }
    bool flush() {
        if (!used) return true;
        size_t n = exchange(used, 0LL);
        return fwrite(output, 1, n, out) == n && fflush(out) == 0;
    }
    bool write(int x, char end = '\n') {
        if (used + 21 > capacity && !flush()) return false;
        used = to_chars(output + used, output + capacity - 1, x).ptr - output;
        if (end) output[used++] = end;
        return true;
    }
};

signed main() {
    FastIo io;
    io.write(-42);
}
```

<a id="a204"></a>

### 08.11　交互式读写

[`misc/interactive_io.hpp`](algo/misc/interactive_io.hpp) · 23 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　按行解析回复并保证发出的询问已刷新。
- **复杂度**　行长 L，取行及暂存 O(L)，另计各字段提取、输出与同步。
- **限制**　每次读一整行，EOF 或提取失败返回 false。已读字段可能改变，末尾多余字段随行丢弃。
- **接口**　InteractiveIo(in,out)，read_line(x,...) 读一行，send(x,...) 以空格分隔并刷新。
- **思路**　把本行移入独立的命名流，下一行不继承进制、错误等状态。每发一行立即刷新。
- **测试**　[misc_io](tests/misc_io.cpp) · [misc_streams](tests/misc_streams.cpp)

```cpp
struct InteractiveIo {
    istream& in = cin;
    ostream& out = cout;
    bool read_line(auto&... values) {
        string s;
        if (!getline(in, s)) return false;
        istringstream row(move(s));
        return bool((row >> ... >> values));
    }
    void send(const auto& first, const auto&... rest) {
        out << first;
        ((out << ' ' << rest), ...);
        out << endl;
    }
};

signed main() {
    istringstream in("4 5");
    ostringstream out;
    InteractiveIo io(in, out);
    int a, b;
    if (io.read_line(a, b)) io.send(a + b);
}
```

<a id="a205"></a>

### 08.12　单调时钟计时

[`misc/timer.hpp`](algo/misc/timer.hpp) · 13 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　统计实际经过时间或检测软时限。
- **复杂度**　每次 O(1)，空间 O(1)。
- **限制**　单位秒，经过时间包括等待，与评测机 CPU 时间可能不同。
- **接口**　Timer t，t.seconds() 读秒，t.expired(limit) 判断是否超时。
- **思路**　构造时记录 steady_clock 的时间点，避免系统时间回拨。
- **测试**　[misc_io](tests/misc_io.cpp) · [misc_streams](tests/misc_streams.cpp)

```cpp
struct Timer {
    using Clock = chrono::steady_clock;
    Clock::time_point start = Clock::now();
    double seconds() const {
        return chrono::duration<double>(Clock::now() - start).count();
    }
    bool expired(double limit) const { return seconds() >= limit; }
};

signed main() {
    Timer t;
    bool stop = t.expired(1.9);
}
```

<a id="a206"></a>

### 08.13　本地调试宏

[`misc/debug.hpp`](algo/misc/debug.hpp) · 11 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　打印表达式、行号与值。
- **复杂度**　耗时和空间由表达式与输出决定，关闭后无运行开销。
- **限制**　用 -DLOCAL 开启，表达式需能写入 cerr，不应依赖调试语句的副作用。
- **接口**　DBG(x) 写入标准错误流。
- **思路**　用条件编译在提交时去掉求值过程。
- **测试**　[misc_io](tests/misc_io.cpp) · [misc_streams](tests/misc_streams.cpp)

```cpp
// 本地调试加 -DLOCAL，提交时不求值。
#ifdef LOCAL
#define DBG(x) (cerr << "[" << __LINE__ << "] " << #x << " = " << (x) << '\n')
#else
#define DBG(x) ((void)0)
#endif

signed main() {
    int x = 3;
    DBG(x);
}
```

<a id="a207"></a>

### 08.14　可复现随机数据

[`misc/random_data.hpp`](algo/misc/random_data.hpp) · 70 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　生成整数数组、树、简单图及连通简单图。
- **复杂度**　序列、树及赋权线性。稀疏图期望 O(m log(m+1)+1)，原地归并缺临时空间时再乘对数。稠密图 O(m+1)。图空间 O(m+1)。
- **限制**　固定种子，同一标准库下复现。长度非负，容器可分配，l ≤ r。简单图边数合法，连通时 n ≥ 1 且 m ≥ n−1。分布不保证均匀。
- **接口**　RandomData(seed)，integer(l,r)，sequence(n,l,r)，tree(n)，graph(n,m,connected)，weighted(edges,l,r)。
- **思路**　边表首列借作树的点排列。稀疏图按剩余缺口抽边，归并去重。超过完全图四分之一时枚举补图按边号抽样。
- **测试**　[misc_containers](tests/misc_containers.cpp) · [misc_streams](tests/misc_streams.cpp)

```cpp
struct RandomData {
    mt19937_64 rng;
    explicit RandomData(u64 seed) : rng(seed) {}
    int integer(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
    vector<int> sequence(int n, int l, int r) {
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = integer(l, r);
        return a;
    }
    vector<pair<int, int>> tree(int n) {
        vector<pair<int, int>> e(n);
        for (int i = 0; i < n; ++i) e[i].first = i + 1;
        ranges::shuffle(e, rng);
        for (int i = 1; i < n; ++i) e[i].second = e[integer(0, i - 1)].first;
        if (n) e.erase(e.begin());
        return e;
    }
    vector<pair<int, int>> graph(int n, int m, bool connected = false) {
        if (n < 0 || m < 0 || (connected && (!n || m < n - 1)))
            throw invalid_argument("invalid graph size");
        i128 total = (i128)n * (n - 1) / 2;
        if (m > total) throw invalid_argument("too many edges");
        vector<pair<int, int>> e;
        if (connected) e = tree(n);
        e.reserve(m);
        for (auto& [u, v] : e)
            if (u > v) swap(u, v);
        // 稠密时枚举补图，稀疏时每批抽当前缺口，再归并去重。
        if ((i128)m * 4 > total) {
            vector<char> used(total);
            for (auto [u, v] : e) used[(i128)(u - 1) * (2 * n - u) / 2 + v - u - 1] = 1;
            vector<int> free;
            free.reserve(total - e.size());
            for (int i = 0; i < ssize(used); ++i)
                if (!used[i]) free.push_back(i);
            ranges::shuffle(free, rng);
            for (int i = e.size(); i < m; ++i) used[free.back()] = 1, free.pop_back();
            e.clear();
            int k = 0;
            for (int i = 1; i <= n; ++i)
                for (int j = i + 1; j <= n; ++j)
                    if (used[k++]) e.emplace_back(i, j);
        } else {
            ranges::sort(e);
            while (ssize(e) < m) {
                int k = e.size();
                for (int i = k; i < m; ++i) {
                    int u = integer(1, n), v = integer(1, n);
                    if (u != v) e.push_back(minmax(u, v));
                }
                sort(e.begin() + k, e.end());
                inplace_merge(e.begin(), e.begin() + k, e.end());
                e.erase(unique(e.begin(), e.end()), e.end());
            }
        }
        ranges::shuffle(e, rng);
        return e;
    }
    vector<array<int, 3>> weighted(const vector<pair<int, int>>& edges, int l, int r) {
        vector<array<int, 3>> a;
        a.reserve(edges.size());
        for (auto [u, v] : edges) a.push_back({u, v, integer(l, r)});
        return a;
    }
};

signed main() {
    RandomData gen(42);
    auto edges = gen.weighted(gen.graph(4, 5, true), 1, 10);
}
```

<a id="a208"></a>

### 08.15　GNU 整数哈希表

[`misc/pbds.hpp`](algo/misc/pbds.hpp) · 19 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　支持频繁删插的整数映射。
- **复杂度**　分布正常时均摊 O(1)，单次最坏 O(n)，空间 O(n)。
- **限制**　GNU libstdc++。表内扰动固定，填入键后勿改盐。时钟种子只作竞赛扰动，无最坏常数保证。
- **接口**　PbdsMap t，支持 t[x]、find 和 erase。缺键用下标访问会插入零值。
- **思路**　每表选奇乘数，高字节翻到低位参与寻址。使用链式冲突处理，删除直接摘结点，长期换键不积累失效槽。
- **测试**　[misc_containers](tests/misc_containers.cpp)

```cpp
#pragma push_macro("int")
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#pragma pop_macro("int")

// 每个表各取一次扰动，乘积的高位先参与寻址。
struct SaltedHash {
    u64 salt = chrono::steady_clock::now().time_since_epoch().count();
    size_t operator()(u64 x) const {
        return __builtin_bswap64(x * ((salt * 0x9e3779b97f4a7c15ULL) | 1));
    }
};
using PbdsMap = __gnu_pbds::cc_hash_table<int, int, SaltedHash>;

signed main() {
    PbdsMap t;
    ++t[17];
    cout << t[17];
}
```

<a id="a209"></a>

### 08.16　GNU 有序多重集

[`misc/ordered_bag.hpp`](algo/misc/ordered_bag.hpp) · 42 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　重复值的排名、顺序统计、前驱后继。
- **复杂度**　每次 O(log(n+1))，空间 O(n)。
- **限制**　GNU libstdc++。排名从 1 起。总插入次数至多 2⁶⁴−1，返回秩须在有符号 64 位内。
- **接口**　OrderedBag 的 insert 插入，erase 删除一个并返回是否成功。rank 为小于 x 的项数加一，kth、predecessor、successor 无解返回空。
- **思路**　红黑树用正流水号区分副本。以序号 0 和当前最大序号界定值相同的一段，在两侧取严格前驱和后继。
- **测试**　[misc_containers](tests/misc_containers.cpp)
- **整题**　[misc_ordered](examples/misc_ordered.cpp)

```cpp
#pragma push_macro("int")
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#pragma pop_macro("int")

struct OrderedBag {
    using Key = pair<int, u64>;
    __gnu_pbds::tree<Key, __gnu_pbds::null_type, less<Key>, __gnu_pbds::rb_tree_tag,
                     __gnu_pbds::tree_order_statistics_node_update>
        tree;
    u64 id = 0;
    void insert(int x) { tree.insert({x, ++id}); }
    bool erase(int x) {
        auto p = tree.lower_bound({x, 0});
        if (p == tree.end() || p->first != x) return false;
        tree.erase(p);
        return true;
    }
    int rank(int x) const { return tree.order_of_key({x, 0}) + 1; }
    optional<int> kth(int k) const {
        if (u64(k) - 1 >= tree.size()) return nullopt;
        return tree.find_by_order(k - 1)->first;
    }
    optional<int> predecessor(int x) const {
        auto p = tree.lower_bound({x, 0});
        if (p == tree.begin()) return nullopt;
        return (--p)->first;
    }
    optional<int> successor(int x) const {
        auto p = tree.upper_bound({x, id});
        if (p == tree.end()) return nullopt;
        return p->first;
    }
};

signed main() {
    OrderedBag t;
    t.insert(5);
    t.insert(5);
    auto x = t.kth(2);
}
```

<a id="a210"></a>

### 08.17　定长位集与传递闭包

[`misc/bitset_closure.hpp`](algo/misc/bitset_closure.hpp) · 43 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　以动态行数、编译期位宽计算所有点对可达性。
- **复杂度**　设 W=⌈(N+1)/64⌉，T 是缩点 DAG 的传递约简边数。时间 O(m+(n+1+T)W)，输出 (n+1)W 个字，辅助 O(n+W)。
- **限制**　有向邻接表从 1 起，允许重边与自环。n 超过 N 抛 length_error。依赖 GNU 位集的置位扫描。
- **接口**　bitset_closure&lt;N&gt;(g) 返回 n+1 行。reach[i][j] 表示可达，包含零步路径。第 0 行和第 0 位全零。
- **思路**　迭代缩点。先用输出行存直接后继编号，按拓扑序依次并入尚未覆盖的闭包，跳过已知连续段。出栈时同一分量共享结果。
- **测试**　[misc_containers](tests/misc_containers.cpp)

```cpp
template <size_t N> vector<bitset<N + 1>> bitset_closure(const vector<vector<int>>& g) {
    int n = max<int>(0, ssize(g) - 1), t = 0, id = n;
    if (size_t(n) > N) throw length_error("bitset capacity");
    vector<bitset<N + 1>> a(n + 1), tmp(2);
    auto &r = tmp[0], &d = tmp[1];
    // s 左端存未决点，右端存已完成分量的代表。low 弹出后改为负编号。
    vector<int> p(n + 1), e(n + 1), low(n + 1), s(n + 1);
    for (int i = 1; i <= n; ++i)
        for (int u = low[i] ? 0 : i; u;) {
            if (!low[u]) s[low[u] = ++t] = u;
            if (e[u] < ssize(g[u])) {
                int v = g[u][e[u]++];
                if (low[v] < 0) a[u].set(-low[v]);
                if (low[v] > 0) low[u] = min(low[u], low[v]);
                if (!low[v]) p[v] = u, u = v;
                continue;
            }
            if (int v = exchange(u, p[u]), k = low[v]; s[k] != v)
                a[u] |= a[v], low[u] = min(low[u], k);
            else {
                // 出栈前按分量号存直接后继，出栈时改存能到达的原顶点。
                if (d != a[v]) {
                    d = a[v];
                    r.reset();
                    for (int j = d._Find_first(); j <= n; j = d._Find_next(e[s[j]]))
                        if (int x = s[j]; !r[x]) g[x].empty() ? r.set(x) : r |= a[x];
                }
                // 继承下一分量保证可达的连续区间。
                e[v] = id < n && r[s[id + 1]] ? e[s[id + 1]] : id;
                a[v] = r;
                for (int j = k; j <= t; j++) a[v].set(s[j]);
                for (; t >= k; --t) a[s[t]] = a[v], low[s[t]] = -id;
                if (u) a[u].set(id);
                s[id--] = v;
            }
        }
    return a;
}

signed main() {
    auto reach = bitset_closure<64>({{}, {2}, {}});
    cout << reach[1].test(2);
}
```

<a id="a211"></a>

### 08.18　动态位集

[`misc/dynamic_bitset.hpp`](algo/misc/dynamic_bitset.hpp) · 108 行（含主函数） · [公共环境](#公共环境) · [返回索引](#分类索引)

- **用途**　运行期决定位宽，支持位运算、移位、窗口提取与枚举置位。
- **复杂度**　W=⌈n/64⌉。单点与窗口 O(1)，整串和最坏后继 O(W)，存储 O(W)，原地操作额外 O(1)。
- **限制**　位号从 0 起，负移位反向，超宽清零。负长度、越界单点操作和异宽按位运算会抛异常。窗口与后继允许越界起点。
- **接口**　DynamicBitset(n,value) 支持 set、reset、test、flip、count、any、none。window(i) 提取从 i 起的 64 位，越界补零。find_first 与严格后继 find_next(i) 无解返回 n。
- **思路**　低位字在前，末字高位保持零。位移一次拆成整字与余位，按覆盖方向原地搬移。窗口拼接相邻两字，计数并行汇总每个字节。
- **推导**　向左原地移位要从高位块向下写，向右则反向。位移恰为字长倍数时跳过跨块拼接，避免移位 64 位。最后清掉末块中超出真实位宽的部分。
- **测试**　[core](tests/core.cpp) · [linear_algebra](tests/linear_algebra.cpp) · [linear_algebra_extreme](tests/linear_algebra_extreme.cpp)

```cpp
struct DynamicBitset {
    using B = DynamicBitset;
    int n;
    vector<u64> w;
    explicit DynamicBitset(int n = 0, bool value = false) : n(n) {
        if (n < 0) throw invalid_argument("negative bitset size");
        w.assign((u64(n) + 63) / 64, value ? ~0ULL : 0);
        trim();
    }
    B& trim() {
        if (n % 64) w.back() &= (1ULL << (n % 64)) - 1;
        return *this;
    }
    int size() const { return n; }
    bool test(int i) const {
        if (u64(i) >= u64(n)) throw out_of_range("bit index");
        return w[i / 64] >> (i % 64) & 1;
    }
    bool operator[](int i) const { return test(i); }
    B& set(int i, bool value = true) {
        w[i / 64] ^= u64(test(i) != value) << (i % 64);
        return *this;
    }
    B& flip(int i) { return set(i, !test(i)); }
    B& reset(int i) { return set(i, false); }
    B& reset() {
        ranges::fill(w, 0);
        return *this;
    }
    B& set() {
        ranges::fill(w, ~0ULL);
        return trim();
    }
    B& flip() {
        for (auto& x : w) x = ~x;
        return trim();
    }
    // [i,i+64) 的最低位是 i，越界按零。
    u64 window(int i) const {
        if (i >= n || i <= -64) return 0;
        int j = i >> 6;
        u128 x = j < 0 ? 0 : w[j];
        if (j + 1 < ssize(w)) x |= u128(w[j + 1]) << 64;
        return x >> (i & 63);
    }
    B& operator<<=(int k) {
        if (k >= n || k <= -n) return reset();
        int d = abs(k) / 64, r = abs(k) % 64, m = ssize(w) - d;
        if (!r) {
            if (k > 0)
                shift_right(w.begin(), w.end(), d);
            else
                shift_left(w.begin(), w.end(), d);
        } else if (k > 0) {
            for (int i = m; i--;) w[i + d] = w[i] << r | (i ? w[i - 1] >> (64 - r) : 0);
        } else {
            for (int i = 0; i < m; i++)
                w[i] = w[i + d] >> r | (i + 1 < m ? w[i + d + 1] << (64 - r) : 0);
        }
        fill_n(w.begin() + (k > 0 ? 0 : m), d, 0);
        return trim();
    }
    // 经无符号数取反，最小负数也会先在超宽分支清零。
    B& operator>>=(int k) { return *this <<= -u64(k); }
    B& combine(const B& b, auto op) {
        if (n != b.n) throw invalid_argument("bitset size mismatch");
        for (int i = 0; i < ssize(w); ++i) w[i] = op(w[i], b.w[i]);
        return *this;
    }
    B& operator&=(const B& b) { return combine(b, bit_and<>()); }
    B& operator|=(const B& b) { return combine(b, bit_or<>()); }
    B& operator^=(const B& b) { return combine(b, bit_xor<>()); }
    friend auto operator&(B a, const B& b) { return move(a &= b); }
    friend auto operator|(B a, const B& b) { return move(a |= b); }
    friend auto operator^(B a, const B& b) { return move(a ^= b); }
    friend auto operator<<(B a, int k) { return move(a <<= k); }
    friend auto operator>>(B a, int k) { return move(a >>= k); }
    friend auto operator~(B a) { return move(a.flip()); }
    bool operator==(const B&) const = default;
    bool any() const { return ranges::any_of(w, identity{}); }
    bool none() const { return !any(); }
    int count() const {
        int cnt = 0;
        // 每两位、四位、八位并计，乘重复字节 01 横向求和。
        constexpr u64 z = ~0ULL;
        for (u64 x : w) {
            x -= (x >> 1) & (z / 3);
            x = (x & (z / 5)) + ((x >> 2) & (z / 5));
            cnt += ((x + (x >> 4)) & (z / 17)) * (z / 255) >> 56;
        }
        return cnt;
    }
    int find_next(int i) const {
        if (i >= n - 1) return n;
        i = max(i + 1, 0LL);
        u64 m = ~0ULL << (i % 64);
        for (int j = i / 64; j < ssize(w); ++j, m = ~0ULL)
            if (u64 x = w[j] & m) return j * 64 + countr_zero(x);
        return n;
    }
    int find_first() const { return find_next(-1); }
};

signed main() {
    DynamicBitset b(65);
    b.set(64);
    cout << (b >> 64).test(0);
}
```
