# 接口变动与手抄取舍

[原编号总表](../optimization.md) · [命令与实验](method.md) · [旧手册迁移表](../migration.md)

这里按原编号列出会影响调用或抄写范围的变化。每个入口都可单独粘贴。需要几种功能时，把入口一起传给 `make paste`，公共依赖只输出一份。下标来自具体接口，图、树、数组通常从 1 开始，字符串从 0 开始。以下命令以仓库根目录为工作目录。

```sh
make paste NAME="string/suffix_array"
make paste NAME="string/suffix_info string/sais"
make paste NAME="graph/weighted_graph graph/distances"
make demo NAME="tree/lca_rmq"
```

## 数据结构

| 原编号 | 迁移方法 |
|---|---|
| 005 | 一维仍用 `window_extreme(a,k,minimum)`。二维单独取 `data_structure/sliding_window_2d`，调用 `window_extreme_2d`。 |
| 008 | `RelationDsu(n,k)` 的 `unite` 和 `relation` 保持原约定。内部只存每个点到父亲的模差，取消扩域的 `dsu`。 |
| 009 | `auto [r,d]=q.find(x)` 给根和相对根的位移。根可以在队中间。若要从零开始的绝对位置，用 `d+q.t[r].d`。只问两点间隔可直接用 `between`。 |
| 010 | `auto [r,w]=d.find(x)` 给稠密根编号和到根的异或值，旧版直接返回根键。求两键的异或差用 `difference`，未连通返回 `nullopt`。若题目要输出根的原键，可在插入新编号时另存反向表。 |
| 013–016 | 构造、增量和求和调用保留。普通整数查询允许临时量在同宽无符号类型内回绕。前缀二分还要求每项非负且前缀可表示。区间加版本将相邻差分点合存，内部下标与外部闭区间坐标不同。 |
| 019 | `RangeAddTree` 保留 `add`、`set`、`sum`、`maximum` 和 `max_right`。空段更新无效，和为零，最大值为 LLONG_MIN，预算查询返回 l−1。不再有每个叶子的存储位置。只求和或最值可以删去另一种查询和预算功能。 |
| 020 | 保留 `assign`、`sum` 和 `total`。树内只表示翻转点，根编号可为负。只要全局计数，可删去 `take`、`prefix` 和 `sum`，在 `total` 中直接令 `s=sign(root)`，返回 `s>0?n-s+1:-s`。 |
| 021 | `PersistentRangeAdd(a)` 保存静态前缀和，版本 0 是给定初值。超长全零初始域用 `PersistentRangeAdd(n)`，避免实际分配 n 项。 |
| 022 | 静态 `PersistentKth` 改用波列矩阵，保留查询名。构造时按需开启 `with_sums`。只求第 k 小和阈值计数时可省去逐层的和。 |
| 023 | `PersistentMex(a)` 按前缀批量建表，仍可在线查询任意非空 `[l,r]`。 |
| 024 | 频数森林根可以是负数，判空用 `!root`。旧 `largest_mode(p)` 改为 `mode_key(p)`，传第二个参数 `false` 可取最小并列键。只有确定众数之和在有符号 64 位以内时才调用 `mode(p)`。 |
| 025–027 | 连通性仍按时间顺序回调。快照和回退面向本次处理的并查集。颜色路径计数直接抄 `color_path_counts`，已无需时间线段树和回滚并查集。 |
| 028 | `rectangle_union_area` 由 i128 改为 u128。全域矩形面积 (2⁶⁴−1)² 会超过有符号上限。用示例中的 `to_chars` 转十进制，可以保留第 128 位。 |
| 030–031 | 调用不变。精确线段可用有符号 64 位全域。局部函数只在定义域内评价，含平局规则后的胜负至多交换一次。 |
| 032–033 | 调用不变。前缀点积去掉李超树依赖，只要求每次查询和当时已有点的点积可表示。可见斜率仍从全零开始，零高度不计。 |
| 034 | `SegmentBeats(n)` 起初全部未激活，`insert(i,x)` 会重置历史和压低次数。区间和仍用 i128。只查一个点的次数用 `cap_count(i)`，区间返回的内部标记不作答案。只抄加、取小、和与历史最大时可删最低组、次小、压低计数和取大。此时所有非最大值共用中间组，`d` 仍取无符号差。 |
| 040 | 仍需在线插删、排名或随时取值，取 `data_structure/ordered_treap`。删除按相同键中的最早存活编号，负值另存，活动元素数用 `size()`。初值和全部费用已知、只问每人付款次数时取 `data_structure/purchase_counts`，两个输入从 1 起，结果的第 0 格为零。 |
| 041 | `weighted_sum(l,r,k)` 的权为从 1 起的局部排名的 k 次幂，k=0 就是区间和。只有这个结果取模。`position(id)` 对已删编号返回 0。K=0 时另有区间加与翻转。 |
| 042 | 单纯的有根 LCA 抄 `DynamicLca`，只接受 `link(根,父亲)`，非根不改树。原通用 `LinkCutTree` 可以把非根端点换成根再接入。只有求和版允许正模。`edge_product` 两点不相邻返回空，`subtree_size` 含自身。两者 `cut_parent(x)` 都保留 x 下方子树，断开时 `lca` 返回 0。原 `path_sum(x,y)`、`path_xor(x,y)`、`path_min(x,y)` 分别在 `LinkCutTree<>`、`LinkCutXor`、`LinkCutMin` 上写成 `query(x,y)`。断开返回 `nullopt`，求和结果为 `optional<i128>`，另两种为 `optional<int>`。只做有根 LCA 另取 `data_structure/dynamic_lca`。原来不接收 `make_root` 的返回值仍然有效。 |
| 046 | 原接口不变。最小极差只需普通并查集，单独抄 `data_structure/spanning_width` 不再带出 `RecentForest`。 |
| 049、052 | `mo` 的 `get` 收到原询问号，答案须在 int 内，结束时窗口可能非空。自定义 `mo_order` 的 `key` 返回 pair。回滚版按右端递增，把左侧临时点按位置递减加入，然后反向撤销。 |
| 050 | `mode_frequency(a,q)` 只返回次数。a 仍可移动传入，q 无占位。新的导出片段不依赖 mo 或 ranks。 |
| 051–053 | 通用带修、回滚和树上莫队仍取 `mo_updates`、`rollback_mo` 和 `tree_mo`。原例题函数单独导出，带修去重仍用 `Q` 和 `R` 操作，取 `data_structure/distinct_with_updates`，最远等值下标差取 `data_structure/equal_span`，频次乘值取 `data_structure/max_frequency_product`，路径去重取 `data_structure/path_distinct`。 |
| 054–057 | `scan_axes` 使用从 0 开始的事件列表。矩形和、长方体和与四维链输入没有额外占位。`strict_dominance` 的点号和维号从 1 开始，每一维都必须严格较大。只查一对点可照旧写 `s=strict_dominance(a)` 和 `s[i][j]`。默认行可能被截短，位号也可以重排。原代码按点号访问 `s[i].w` 时改用 `strict_dominance(a,true)`。 |
| 056 | `dominance_chain` 的点权仍用 int，结果由 `optional<int>` 改为 `optional<i128>`，避免大权链溢出。 |
| 058 | `parallel_kth(a,ops)` 的 Q 和 C 格式不变。槽数为数组长度加赋值数，它和询问条数分别不超过 2³¹−1。槽值及赋入值均可达有符号 64 位两端。 |

## 树与图

| 原编号 | 迁移方法 |
|---|---|
| 060 | `h.path(...)` 完成原有分段后返回 LCA。只需要分段可忽略返回值，同一条路径的后续运算可以直接用返回值。 |
| 061 | `LcaRmq(g,root)` 直接建线性大小的常数时间查询表。已建树剖可照旧传 `LcaRmq(h)`。内部从倍增表改为标签、位掩码和链顶跳点。 |
| 063 | 旧 `t.before(a,b)` 改为 `t.key(a)<t.key(b)`。成员 `h` 改为专用树剖，保留 `parent`、`in`、`out`、`rev`、`top` 与祖先、LCA 查询，不再提供 `depth` 等通用状态。断开时 `t.lca(u,v)` 返回 0，`t.h.lca(u,v)` 返回虚根 `t.h.root`。 |
| 065–069 | 仅抄点分治时会带上 WeightedGraph 类型，从边表转换还需 `weighted_graph`。虚树包含原根和所需 LCA，`index` 对这类补点也可能非零。`keys`、起点和目标列表均无 0 号占位，局部树点号从 1 起。 |
| 073–075 | 手工建图的边类型与 `graph_inf` 在 `graph/weighted_arc`。从边表建图取 `graph/weighted_graph`。只求距离选 `graph/distances`，需要父亲、入边编号或确定顺序选 `graph/dijkstra`。最短树在点确定前优先选择较轻的末边。相同距离与末边权时不依赖具体边号或出队次序。 |
| 076 | 仍传原始无向边表，每次独立改权。只查询 `p.query(id,w)`，删边用 `p.query(id)`。原权和新权都要非负，点数加一及边数均须不超过 `UINT32_MAX`，权值和距离保留 64 位。 |
| 077 | 传边表的 Bellman–Ford 用 `graph/signed_paths`，传邻接表的队列法另取 `graph/spfa`。两者均支持 `s=0`，可达负环返回 `nullopt`。 |
| 078 | 原 `Floyd(n,e).dist` 用 `floyd(n,e)`。无向取环及距离用 `auto [c,d]=min_cycle(n,e)`。两者均直接用 `LLONG_MAX` 标记无穷。 |
| 079 | `discount_paths` 保持调用。单独做矩阵乘法用 `graph/min_plus`，可传第三个矩阵作为取最小的初值。只更新一行可取 `graph/min_plus_row`。 |
| 081 | 有正步长时，改用 `p.minimum(i)` 代替 `p.dist[i]`，仍按原始最小正步长的余数查询。内部只为约去公因子后可达的类建表。区间计数仍用 `p.count(l,r)`。 |
| 082 | `Scc` 保留分量编号、个数与缩点。只要编号可取 `graph/scc_ids`，传入逐点取下一条出边的函数。该函数会被消耗，重复使用时须重置游标。 |
| 085 | `Lowlink(n,edges)` 及结果字段不变。边号从 1 开始，自环只保留定向，不进入任何点双。 |
| 086 | 旧 `BlockCutPaths(a,Lowlink(n,edges))` 直接写 `BlockCutPaths(a,edges)`。不需要抄 Lowlink 和通用树剖。计数、改权、最小值照旧。单独用 `path` 时，断开前可能已调用回调，只有返回非零才提交累积结果。 |
| 087 | `Cactus(n,edges)` 调用不变。只需一棵常数时间 LCA。手抄 061 时，保留四个数组和 low、build、lca 即可，两个显式构造器都可省。n 必须小于 INT32_MAX。非法重环抛出 `invalid_argument`，断开返回 −1。 |
| 088、092 | `TwoSat::new_variable(k)` 分配连续 k 个新变量，返回第一个。省略 k 时分配一个。`RangeSat` 仍把区间蕴含加入同一份 `TwoSat`，所有约束加入后再调用 `solve`。 |
| 091、093 | 保留 `g` 和 `add(l,r,a,b,w)`。线段树版本还有 `to_range` 与 `from_range`，原内部的 `up[i]`、`down[i]` 改成 `up(i)`、`down(i)`。分块稀疏表只为部分起点保留长段。自行加一个虚点可写 `int u=t.g.size(); t.g.emplace_back();`，代替两版原来的 `node()`。 |
| 094、095、097、107、108 | 着色仍让分量最小编号点取 1。匹配和反链可返回不同的合法最优见证。路径覆盖只用原边，反链按可达关系。 |
| 096、098、099 | Dinic 残量弧号和点号上限为 INT32_MAX，费用、容量和流量不缩窄。流量超过单次 limit 可续送。上下界流的 `flow` 按加边顺序从 1 开始，重复调用会重建。点数按带辅助点的 n+2 或拆点的 2n 核算。点割只要求最优值能表示，有限值越界抛出 `overflow_error`。 |
| 100、109 | 求完最大流后，`cut_components(f,s,t)` 返回分量数与逆拓扑编号，1 和 k 是强制两侧。删边的 `remove_flow_edge` 返回流值损失并修改网络。直接调用 `disable` 只清容量，不保证守恒。 |
| 101、102 | 整数最小费用流可只取 `graph/integer_cost_flow`。原 `graph/min_cost_flow` 仍含实数和整数，正反残量弧共用 `f.cost[id]` 中的一份原价，原来的 `f.arc[i].cost` 不再存储。读反向费用时要在距离上减去原价，避免取反最小整数。实数费用默认容差由 1e-12 改为零，按二进制输入精确比较。传 `1e-12L` 可沿用旧阈值，计价与比较仍采用新版的精度规则。正容差可能导致非最优流和后续残量负环，返回空时不保证撤销已送出的流量。同价批次总量须能精确转 long double。超域可能抛 overflow_error。上下界费用流只依赖整数部分。 |
| 103、104 | 仍用 `maximum_assignment` 与 `balanced_assignment`。前者允许缺边，后者需要偶数阶完全方阵。内部行势已删，同权时不固定具体排列。 |
| 105、106 | 两个入口不变，均依赖 `graph/profit_cut`。点数与 2m+2 受有符号 32 位限制。闭合图的正权和允许等于 LLONG_MAX，返回的点集是最优集交集。密度图允许重边和自环。 |

## 字符串

| 原编号 | 迁移方法 |
|---|---|
| 112 | 求前缀函数单取 `string/prefix_function`。只做模式匹配时取 `string/kmp`，传文本和模式，返回匹配起点。 |
| 113 | `step(i,x)` 代替直接访问 `go[i][x]`，x 在 0 到 25 之间。每次 `append` 已返回新前缀的失配长度。查询原串加临时后缀的失配表用只读 `query`，原状态保持不变。长度 i>0 的旧表项可从 `go[i].back-1` 取出，空前缀为 0。 |
| 114 | `z_function(s)` 计算自身 Z 数组。旧 `z_match(s,p)` 改为 `z_function(s,p)`。显式空模式写 `z_function(s,"")`，返回全零。省略参数或传 `{}` 表示自身比较。 |
| 115 | 不再为独子分配 26 个槽。沿一条边走用 `step(u,c)`，缺边返回 0。整串定位仍用 `find(s)`，缺失返回 −1。前缀和与终点权值分别在 `tr[u].pass` 和 `tr[u].terminal`。 |
| 116 | `insert(x)` 改为 `add(x)`，`erase(x)` 改为 `add(x,-1)`。每次增减一份，删除不存在的键仍返回 false。极小极大值直接读根。 |
| 117 | 根仍用从 0 开始的空句柄，`merge(x,y)` 清空 y。先前若以 `tr[0]` 读空树，改用 `sum(0)` 或 `count(0,x)`。内部可以复用第 0 槽。Bits≤32 时 `sum(p)` 改为 unsigned，左移 32 位之前先转 u64。`increment(p)` 会返回异或值的变化量，可以忽略。 |
| 118 | 调用不变。低度点的 `shift` 存孩子的异或和，不能对所有点套用统一的偏移公式。用 `value(u)` 读取单点。 |
| 119 | 把 `subtree_distance_xor(h,a)` 改为 `subtree_distance_xor(h.parent,a)`。有父亲数组时可以省掉全部树剖代码，根的父亲填 0。 |
| 120 | 追加、计数和最大异或调用不变。内部版本号为最近位置，n 不超过 INT32_MAX，各版的异侧表起点不超过 UINT32_MAX。不确定最大长度时可不传预留容量。 |
| 123 | 只求后缀序把 `SuffixArray::doubling(s)` 换成 `suffix_array(s)`。要逆排名、高度和不同子串数取 `string/suffix_info`，仍可构造 `SuffixArray a(s)` 再调 `a.distinct()`。已有排序只要高度时，取 `string/kasai`，调用 `kasai(s,rank,move(sa))` 可直接复用排序空间。仍需原序则传 `sa`。 |
| 124 | `SuffixLcp(s)` 保留 `lcp` 和 `compare`，逆排名改为直接读 `vector<uint32_t> rank`，`data` 自持原串。独立 `kasai` 可写入 32 位或 64 位逆排名。旧成员 `suffix` 不再常驻。若还需要 `sa` 和 `height`，可用 `SuffixArray a(s)` 后对 `a.height` 建 `BlockRmq`，两不同非空后缀的查询区间为较小排名加一到较大排名。 |
| 125 | 线性时间排序仍用 `sais(s)`。可以将顺序交给 `kasai` 或 `SuffixArray(s,order)`。 |
| 127 | `SuffixAutomaton` 与 `SparseSam` 的构造、插入、匹配和计数保留。直接查边写 `sam.go(p,x)`。稠密版 x 在 0 到 25 之间，整数版接受整个有符号 64 位值域。只要构造和不同子串数时，可省略 `occurrences` 及 `matches`。 |
| 128 | `generalized_sam(trie)` 仍以 `pass` 为权。状态编号顺序可能变化，不要用编号大小推断长度或插入顺序。 |
| 129 | 两种构造和查询参数都保留。单串 `query` 仍以结束下标加一作为标签，内部改成倒读后记录起点。只做文档查询可省去 `longest_prefix`。 |
| 130 | `palindrome(l,r)` 仍判断从 0 开始的半开区间。旧奇半径 `odd[i]` 改用 `(len[2*i+1]+1)/2`，偶半径 `even[i]` 改用 `len[2*i]/2`。 |
| 131 | 令 `x=c-'a'`。原转移 `st[p].next[x]` 改为 `go(p,x)`，无边返回 0。原回滚版的 `quick[p][x]` 改为 `direct(p,x)`。 |
| 135 | 旧 `BorderSeries b(k)` 改为 `BorderSeries b`，不再设分块阈值。逐项 `append` 保留，长度至多 `INT32_MAX`。 |

## 动态规划

| 原编号 | 迁移和适用条件 |
|---|---|
| 137 | 01 和完全背包取 `dp/knapsack`。只取 `dp/knapsack_bounded` 已包含这两种及多重背包。分组背包另取 `dp/knapsack_group`。 |
| 139 | `reroot_distances(g,w)` 调用不变，省略点权仍把每点当作 1。点号要能放入 int32_t，返回值保持 i128。 |
| 140 | `dp/submask` 只导出 `for_each_submask`。求 `min_partition_cost` 单独取 `dp/partition_cost`。 |
| 143 | `Unicyclic(g)` 的分量、环序、父亲和剥叶顺序仍可读。求独立集时按值接收权数组，若不再使用原数组可传 `move(w)`。 |
| 145 | `DynamicIndependentSet(g,w)`、`set(u,w)` 和 `best()` 不变。内部取消独立的 Hld 和每链线段树，点号、辅助父子号和子树大小用 32 位。 |

## 数学

| 原编号 | 迁移和适用条件 |
|---|---|
| 150 | `Sieve(n)` 默认用 `int32_t` 存 `primes`、`min_prime` 两张表。若 n 超过 `INT32_MAX` 或需要原有的 `vector<int>` 成员，改用 `PrimeTable<int>`。因子和约数查询仍返回 `vector<int>`。 |
| 153 | 只求贝祖系数取 `math/exgcd`。求正解统计取 `math/positive_solutions`，它同时带入 `exgcd`。 |

## 线性代数

| 原编号 | 迁移和适用条件 |
|---|---|
| 160 | `XorBasis` 的方法不变。若直接读行，取 `row[0..rank)`，主元递增，每个主元只在本行出现。满秩时把第 2⁶⁴ 项的序号写成 `u128(1) << 64`。 |
| 161、162 | 图上只求最大游走异或值，取 `linear_algebra/xor_walk` 即可。它独立消元。另需线性基时显式加上 `linear_algebra/xor_basis`。区间接口不变。 |
| 163 | `WideXorBasis(bits)` 仍接收低位字在前的数组。内部行长可不同，按插入顺序保留。错宽输入即使已经满秩仍会报错。 |

## 杂项

| 原编号 | 迁移方法 |
|---|---|
| 166 | `misc/fractional` 导出 `max_ratio`，按值接收整数对数组，不保留原数组时可传 `move(a)`。求 `min_ratio_route` 单独取 `misc/ratio_route`。 |
| 167 | 实数极大化 `argmax_real` 取 `misc/ternary_search`，整数极小化 `argmin_int` 单独取 `misc/argmin_int`。 |
| 178 | `bitset_closure<N>(g)` 的 N 是点数上界，保留 1 起点、零步可达和第 0 行全零。依赖 GNU libstdc++ 的置位枚举。静态宽度按上界另加一位，返回矩阵随 N 分配。 |
| 179 | 位号从 0 起，负移位反向。保留 `window(i)` 的两端补零、`find_next(i)` 严格大于 i、无解等于位宽。读写非法位号和组合不同宽度仍抛异常。位与字的映射见 `misc/dynamic_bitset`。 |
