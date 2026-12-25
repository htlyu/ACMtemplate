# 接口变动与手抄取舍

[原编号总表](../optimization.md) · [命令与实验](method.md) · [旧手册迁移表](../migration.md)

本页写给用过旧模板的人，只讲换到新模板时调用怎么变、手抄时哪些可以不抄。原编号指[研究清单](../research.tsv)第 1 列，和旧手册的代码块编号是两套。后来新增的多项式、几何、数论等模板没有旧编号，这里不列。

有些模板有两份。`<名称>.hpp` 是正常版，用课本写法，默认抄它。`<名称>_fast.hpp` 是优化版，写在 `namespace fast` 里，用法基本一样，调用时加 `fast::`。两份都保留，下面没写“优化版”的地方说的都是正常版。优化版要配套用，例如 `fast::VirtualTree` 收的是 `fast::Hld`。

全库现在默认输入合法，数的绝对值不超过 10⁹，答案在 `long long` 内。代码不再抛异常，也不检查溢出。结果大多是 `int`（已定义成 `long long`），走不到或无解的最小费用返回 `inf`（4·10¹⁸），最大值返回 `-inf`。以前判断 `LLONG_MAX`、`LLONG_MIN`、`graph_inf` 的地方都要跟着改。

每个入口都可单独粘贴。需要几种功能时，把入口一起传给 `make paste`，公共依赖只输出一份。下标以具体接口为准，图、树、数组通常从 1 开始，字符串从 0 开始。以下命令在仓库根目录运行。

```sh
make paste NAME="string/suffix_array"
make paste NAME="string/suffix_info string/sais"
make paste NAME="graph/weighted_graph graph/distances"
make demo NAME="tree/lca_rmq"
```

## 数据结构

| 原编号 | 迁移方法 |
|---|---|
| 005 | 一维用 `window_extreme(a,k,minimum)`。二维单独取 `data_structure/sliding_window_2d`，调用 `window_extreme_2d(a,h,w,minimum)`。最后一个参数必须写，`true` 求最小值，`false` 求最大值。 |
| 008 | `RelationDsu(n,k)` 的 `unite` 和 `relation` 用法不变，关系未知时 `relation` 仍返回 −1。内部只存每个点与上级的差，不再用扩域的 `dsu`。 |
| 009 | `auto [r,d]=q.find(x)` 给代表 r，以及 x 的位置减去 r 的位置。代表可以在队中间。若要从零开始的队内位置，用 `d+q.t[r].d`。只问两人中间隔几个人可直接用 `between`，不同队返回 −1。 |
| 010 | `auto [r,w]=d.find(x)` 给代表的内部下标，以及 x 与代表的异或值，旧版直接返回代表的原键。求两键的异或差用 `difference`，未连通返回 `nullopt`。若题目要输出代表的原键，另存一张从内部下标到原键的表。 |
| 013–016 | 构造、增量和求和的调用不变。前缀二分 `lower_bound(k)` 要求每项非负，找不到返回 n+1。区间加的两个版本把相邻两个差分点存在一格，直接读内部数组时下标和外面的不同。 |
| 019 | `RangeAddTree` 保留 `add`、`set`、`sum`、`maximum` 和 `max_right`。空段更新无效，空段的和为零，最大值为 `-inf`，`max_right` 返回 l−1。不再记录每个叶子的节点号，单点的值用 `sum(i,i)` 读。只求和时可删最大值，只求最值时可删和与 `max_right`。 |
| 020 | 保留 `assign`、`sum` 和 `total`。树里只存翻转点，根编号可以是负数。只要全局计数，可删去 `take`、`prefix` 和 `sum`，在 `total` 中直接令 `s=sign(root)`，返回 `s>0?n-s+1:-s`。 |
| 021 | `PersistentRangeAdd(a)` 用 a 作初值，版本 0 就是初始数组。初值全为零时用 `PersistentRangeAdd(n)`，n 很大也不会真的开 n 项。 |
| 022 | 静态 `PersistentKth` 改用波列矩阵，查询名仍是 `kth`、`count_less`、`top_sum`。要用 `top_sum`，构造时第二个参数传 `true`。只求第 k 小和小于 x 的个数时，可以不抄 `sums`。 |
| 023 | `PersistentMex(a)` 一次建好所有前缀，仍可在线查询任意非空 `[l,r]`。 |
| 024 | 旧 `largest_mode(p)` 改为 `mode_key(p)`，传第二个参数 `false` 可取最小的众数。`mode(p)` 返回最高次数与众数之和，构造时关掉 `with_sum` 就不能用它。判空用 `!root`。优化版的根可以是负数，不要用 `root>0` 判断，数和总个数也不能超过 20 亿。 |
| 025–027 | 连通性仍按时间顺序回调，`run` 每次传入时刻和当前并查集。快照和回退由 `RollbackDsu` 提供。颜色路径计数直接抄 `color_path_counts(color,edges)`，边表是 `vector<array<int,2>>`，不再需要时间线段树和回滚并查集。 |
| 028 | `rectangle_union_area` 直接返回 `int`，可以用 `cout` 输出。旧版返回 `i128`，原来的转换代码可以删掉。 |
| 030–031 | 调用不变。`add` 和 `query` 返回函数的编号，0 表示这里没有函数。只在一段上有效的函数，不会在这一段以外求值。自己换函数时，任意两个函数的胜负至多交换一次才能用。 |
| 032–033 | 调用不变。前缀点积不再依赖李超树。可见斜率仍从全零开始，零高度不计。 |
| 034 | `SegmentBeats(n)` 起初每个位置都是空的，`insert(i,x)` 放入数，并重置这个位置的历史和压低次数。区间和现在是 `int`。`query(l,r)` 的 `sum`、`count`、`mx`、`mn`、`history` 是答案，其他成员是内部标记，不要读。只查一个点的压低次数用 `cap_count(i)`。正常版只抄加、取小、和与历史最大时，可删最小值那一套（`mn`、`second_min`、`low_count`、`lo`）、`caps` 和 `chmax`，不是最大值的数都用 `mid` 标记。 |
| 040 | 仍需在线插删、排名或随时取值，取 `data_structure/ordered_treap`。`erase(x)` 删最早插入的那个 x，元素个数用 `size()`。初值和全部费用已知、只问每人付款次数时取 `data_structure/purchase_counts`，调用 `purchases(a,c)`，两个输入从 1 起，结果的第 0 格为零。 |
| 041 | `weighted_sum(l,r,k)` 把区间内第 1、2、3 项依次乘 1ᵏ、2ᵏ、3ᵏ 再求和，k=0 就是区间和。k 不能超过模板参数 K。传了模数时，只有这个结果取模。`position(id)` 对已删编号返回 0。K=0 时另有区间加与翻转。 |
| 042 | 只做有根 LCA 时抄 `data_structure/dynamic_lca` 的 `DynamicLca`，它只接受 `link(根,父亲)`，x 不是根时返回 false，不改树。通用的 `LinkCutTree` 会先把 x 换成根再接入。模数只能用在求和版。原 `path_sum(x,y)`、`path_xor(x,y)`、`path_min(x,y)` 分别在 `LinkCutTree<>`、`LinkCutXor`、`LinkCutMin` 上写成 `query(x,y)`，都返回 `optional<int>`，断开返回 `nullopt`。`edge_product` 两点不相邻返回空，`subtree_size` 含自身。两者的 `cut_parent(x)` 都保留 x 下方子树，断开时 `lca` 返回 0。`make_root` 没有返回值。 |
| 046 | 最小极差 `minimum_spanning_width(n,edges)` 接口不变，不连通返回空。它只需普通并查集，单独抄 `data_structure/spanning_width` 不再带出 `RecentForest`。同组的 044 现在写 `RecentForest(n)`，不用传边数。045 的 `RangeComponents(n,edges)` 收 `vector<array<int,2>>`。 |
| 049、052 | `mo` 的 `get` 收到原询问号，从 0 起，结束时窗口可能非空。正常版的莫队自己排序，优化版才用 `mo_order`。自己调用 `mo_order` 时，`key(i)` 要返回第 i 问的左右端 pair。回滚版按右端递增，把左侧临时点按位置递减加入，然后反向撤销。 |
| 050 | `mode_frequency(a,q)` 只返回次数。a 从 1 起，q 无占位。它不依赖 `mo` 或 `ranks`。 |
| 051–053 | 通用带修、回滚和树上莫队仍取 `mo_updates`、`rollback_mo` 和 `tree_mo`。原例题函数单独导出。带修去重取 `data_structure/distinct_with_updates`，`'Q'` 是询问，其他字母都是修改，旧的 `'R'` 照样能用。最远等值下标差取 `data_structure/equal_span`，频次乘值取 `data_structure/max_frequency_product`，路径去重取 `data_structure/path_distinct`。 |
| 054–057 | `scan_axes` 使用从 0 开始的事件列表。矩形和、长方体和与四维链输入没有额外占位。`strict_dominance` 的点号和维号从 1 开始，每一维都必须严格较大。只查一对点可照旧写 `s=strict_dominance(a)` 和 `s[i][j]`。默认的行可能较短，位号也会重排。原代码按点号访问 `s[i].w` 时改用 `strict_dominance(a,true)`。 |
| 056 | `dominance_chain` 仍返回 `optional<int>`，和旧版一样。没有点时返回空。 |
| 058 | `parallel_kth(a,ops)` 的询问仍是 `{'Q',l,r,k}`，改值仍是 `{'C',位置,新值,0}`。除 `'Q'` 外，任意字母都当作改值。 |

## 树与图

| 原编号 | 迁移方法 |
|---|---|
| 060 | `h.path(...)` 完成原有分段后返回 LCA。只需要分段可忽略返回值，同一条路径的后续运算可以直接用返回值。 |
| 061 | `LcaRmq(g,root)` 直接建表，之后每次查询是常数时间。已建树剖可照旧传 `LcaRmq(h)`。不再用倍增表。 |
| 063 | 旧 `t.before(a,b)` 已去掉。比较两个权值时，升序建的树写 `a<b`，降序建的树写 `a>b`。优化版可以统一写 `t.key(a)<t.key(b)`，正常版没有 `key`。成员 `h` 改为专用树剖，保留 `parent`、`in`、`out`、`rev`、`top` 与祖先、LCA 查询，不再提供 `depth` 等其他成员。断开时 `t.lca(u,v)` 返回 0，`t.h.lca(u,v)` 返回虚根 `t.h.root`。 |
| 065–069 | 仅抄点分治时会带上 WeightedGraph 类型，从边表转换还需 `weighted_graph`。虚树包含原根和补上的 LCA，`index` 对这些补上的点也返回非零编号。`keys`、起点和目标列表均无 0 号占位，虚树里的点号从 1 起。根是关键点时断不开，`virtual_cut` 返回 `inf`，旧版返回 −1，判断要改。 |
| 073–075 | 手工建图的边类型在 `graph/weighted_arc`，每条边是 `{终点,边权,编号}`。`graph_inf` 已去掉，走不到的距离是 `inf`。从边表建图取 `graph/weighted_graph`。只求距离选 `graph/distances`，需要父亲、入边编号或确定顺序选 `graph/dijkstra`。距离相同时，`dijkstra` 优先选末边较轻的路。连末边也一样重时，不保证选哪一条。 |
| 076 | 仍传原始无向边表，每次独立改权。改权查询写 `p.query(id,w)`，删边写 `p.query(id)`，走不到返回 `inf`。原权和新权都要非负。 |
| 077 | 传边表的 Bellman–Ford 用 `graph/signed_paths` 的 `bellman_ford(n,edges,s)`，传邻接表的队列法另取 `graph/spfa`。两者均支持 `s=0`，表示每个点都是起点。走得到负环返回 `nullopt`，走不到的点距离是 `inf`。 |
| 078 | 原 `Floyd(n,e).dist` 用 `floyd(n,e)`。无向取环及距离用 `auto [c,d]=min_cycle(n,e)`。两者都用 `inf` 表示走不到，没有环时 c 也是 `inf`。 |
| 079 | `discount_paths` 保持调用。单独做矩阵乘法用 `graph/min_plus`，可传第三个矩阵作为取最小的初值。只更新一行可取 `graph/min_plus_row`。矩阵里走不到的格子填 `inf`。 |
| 081 | 有正步长时，改用 `p.minimum(i)` 代替 `p.dist[i]`，i 仍是除以最小正步长的余数，凑不出返回 `inf`。内部只存能凑出的那些余数，所以 `p.level` 的下标不是 i。区间计数仍用 `p.count(l,r)`。 |
| 082 | `Scc` 保留分量编号、个数与缩点。只要编号可取 `graph/scc_ids`，传入逐点取下一条出边的函数，没有下一条时返回 0，结果是 `{个数, 编号表}`。这个函数会把出边取完，再用一次前要把取边的位置重置。 |
| 085 | `Lowlink(n,edges)` 及结果字段不变。边号从 1 开始，自环只保留定向，不进入任何点双。 |
| 086 | 旧 `BlockCutPaths(a,Lowlink(n,edges))` 直接写 `BlockCutPaths(a,edges)`。不需要抄 Lowlink 和通用树剖。必经点数 `mandatory`、改权 `set`、最小值 `minimum` 照旧，断开时分别返回 0 和空。正常版没有 `path`，换统计量时改 `pull` 和初值。优化版另有 `path(u,v,visit)`，断开时返回 0，但可能已经调用过 `visit`，要等返回非零再使用累积结果。 |
| 087 | `Cactus(n,edges)` 调用不变。不连通时 `distance` 返回 `inf`，旧版返回 −1，判断要改。输入必须是仙人掌，代码不再检查。它只依赖 061 的 `LcaRmq`，手抄正常版时可省掉收树剖的那个构造函数。优化版自己填表，两个构造函数都可省，只留四个数组和 `low`、`build`、`lca`。 |
| 088、092 | `TwoSat::new_variable(k)` 分配连续 k 个新变量，返回第一个。省略 k 时分配一个。`RangeSat` 仍把区间蕴含加入同一份 `TwoSat`，所有约束加入后再调用 `solve`。 |
| 091、093 | 保留 `g` 和 `add(l,r,a,b,w)`。线段树版本还有 `to_range` 与 `from_range`。正常版仍用数组 `up[i]`、`down[i]` 查线段树节点的点号，优化版改成函数 `up(i)`、`down(i)`，节点编号方式也不同。自行加一个虚点可写 `int u=t.g.size(); t.g.emplace_back();`，代替两版原来的 `node()`。 |
| 094、095、097、107、108 | 着色仍让每个分量编号最小的点取 1。匹配和反链有多种最优方案时，选出的可能和旧版不同。路径覆盖只用原边，反链按可达关系。 |
| 096、098、099 | `max_flow(s,t,limit)` 只送到 limit 为止，再调用一次可接着送。上下界流的 `flow` 按加边顺序从 1 开始，每次调用都从头重算。`vertex_cut` 里不许删的点费用填 `inf`。没有可行的割时返回空，例如不许删端点而 s、t 直接相连，或某条路上的点都不许删。 |
| 100、109 | 求完最大流后，`cut_components(f,s,t)` 返回分量数 k 与编号，编号按逆拓扑序，1 号总在 s 侧，k 号总在 t 侧。删边的 `remove_flow_edge` 返回流量减少了多少，并修改网络。直接调用 `disable` 只清容量，边上有流时要先自己退掉。 |
| 101、102 | 整数最小费用流可只取 `graph/integer_cost_flow`，写 `MinCostFlow<> f(n)`。实数版取 `graph/min_cost_flow`，写 `RealCostFlow f(n)` 或 `MinCostFlow<long double> f(n)`，会带上整数版的代码。实数版默认误差 eps 是 1e-9，可用第二个参数改。原来的 `f.arc[i].cost` 不再存储，边的单价读 `f.cost[id]`，弧的单价读 `f.price(i)`，反向弧自动取负。能走到负环时 `send` 返回空，此时不保证撤销已送出的流量。上下界费用流 `bounded_cost_flow` 只依赖整数版，允许负单价和负环。 |
| 103、104 | 仍用 `maximum_assignment` 与 `balanced_assignment`。前者收 `vector<vector<int>>`，不能配对的格子填 `-inf`，不再用 `optional`，无法全部配对时返回空。后者需要偶数阶、每格都能选的方阵。同权时不固定具体排列。 |
| 105、106 | 两个入口不变，均依赖 `graph/profit_cut`。`maximum_closure` 返回最大权和与点集，有多个最优点集时，返回它们共有的点。密度图允许重边和自环。 |

## 字符串

| 原编号 | 迁移方法 |
|---|---|
| 112 | 求前缀函数单取 `string/prefix_function`。只做模式匹配时取 `string/kmp`，传文本和模式，返回匹配起点。 |
| 113 | `go(i,x)` 代替直接访问 `go[i][x]`，x 在 0 到 25 之间。每次 `append` 已返回新前缀的失配长度。查询原串加临时后缀的失配表用只读 `query`，原状态保持不变。前 i 个字符的失配长度读 `fail[i]`。优化版没有 `fail`，i>0 时读 `row[i].back-1`。 |
| 114 | `z_function(s)` 计算自身 Z 数组，第 0 项是串长。旧 `z_match(s,p)` 改为 `z_function(s,p)`，p 为空时返回全零。传 `{}` 也当作空串，和自己比较时不要写第二个参数。 |
| 115 | 沿一条边走用 `step(u,c)`，c 是小写字母，缺边返回 0。整串定位仍用 `find(s)`，缺失返回 −1。经过某点的权值和与恰好在此结束的权值和分别在 `tr[u].pass` 和 `tr[u].terminal`。正常版每点有 26 个孩子格，优化版不给只有一个孩子的点分配，更省内存。 |
| 116 | `insert(x)` 改为 `add(x)`，`erase(x)` 改为 `add(x,-1)`。每次增减一份，删除不存在的键仍返回 false。最小化最大异或值用 `minimax()`。 |
| 117 | 空集的根仍是 0，`merge(x,y)` 把 y 并入 x 并清空 y。先前若以 `tr[0]` 读空树，改用 `sum(0)` 或 `count(0,x)`。Bits≤32 时 `sum(p)` 是 32 位的 `unsigned`，左移 32 位之前先转 `u64`。`increment(p)` 会返回异或和变化了哪些位，可以忽略。 |
| 118 | 调用不变。邻点不超过 16 个的点，`shift` 存的是孩子的异或和，不是加了多少。读取单点一律用 `value(u)`。 |
| 119 | 把 `subtree_distance_xor(h,a)` 改为 `subtree_distance_xor(h.parent,a)`。有父亲数组时可以省掉全部树剖代码，根的父亲填 0。 |
| 120 | 追加、计数和最大异或调用不变。第二个构造参数只用来预留内存，不确定最大长度时可以不传。 |
| 123 | 只求后缀序把 `SuffixArray::doubling(s)` 换成 `suffix_array(s)`。要逆排名、高度和不同子串数取 `string/suffix_info`，仍可构造 `SuffixArray a(s)` 再调 `a.distinct()`。已有排序只要高度时，取 `string/kasai`，调用 `kasai(s,rank,move(sa))` 可直接复用排序空间。仍需原序则传 `sa`。 |
| 124 | `SuffixLcp(s)` 保留 `lcp` 和 `compare`，逆排名直接读成员 `rank`，类型是 `vector<uint32_t>`，`data` 是原串的副本。旧成员 `suffix` 不再保留。单独调用 `kasai` 时，逆排名写进你传入的 `vector<int>`。若还需要 `sa` 和 `height`，可用 `SuffixArray a(s)` 后对 `a.height` 建 `BlockRmq`，两个不同非空后缀的查询区间为较小排名加一到较大排名。 |
| 125 | 线性时间排序仍用 `sais(s)`。可以将顺序交给 `kasai` 或 `SuffixArray(s,order)`。 |
| 127 | `SuffixAutomaton` 与 `SparseSam` 的构造、插入、匹配和计数保留。直接查边写 `sam.go(p,x)`，没有边返回 0。`SuffixAutomaton` 的 x 在 0 到 25 之间，`SparseSam` 的 x 可以是任意整数。只要构造和不同子串数时，可省略 `occurrences` 及 `matches`。 |
| 128 | `generalized_sam(trie)` 仍以 `pass` 为权。状态编号顺序可能变化，不要用编号大小推断长度或插入顺序。优化版收 `fast::Trie`。 |
| 129 | 两种构造和查询参数都保留。单串 `query` 仍以结束下标加一作为标签。只做文档查询可省去 `longest_prefix`。 |
| 130 | `palindrome(l,r)` 仍判断从 0 开始的半开区间。旧奇半径 `odd[i]` 改用 `(len[2*i+1]+1)/2`，偶半径 `even[i]` 改用 `len[2*i]/2`。 |
| 131 | 令 `x=c-'a'`。原转移 `st[p].next[x]` 改为 `go(p,x)`，无边返回 0。原回滚版的 `quick[p][x]` 只有优化版有对应的 `direct(p,x)`。正常版每个状态只存一个 `quick`，没有这张表。要用 `pop()` 撤销，构造时第二个参数传 `true`。 |
| 135 | 旧 `BorderSeries b(k)` 改为 `BorderSeries b`，不再设分块阈值。逐项 `append(x,w)` 保留，返回当前答案。 |

## 动态规划

| 原编号 | 迁移和适用条件 |
|---|---|
| 137 | 01 和完全背包取 `dp/knapsack`。只取 `dp/knapsack_bounded` 已包含这两种及多重背包。分组背包另取 `dp/knapsack_group`。到不了的状态填 `-inf`。 |
| 139 | `reroot_distances(g,w)` 调用不变，省略点权仍把每点当作 1。返回值是 `vector<int>`，可以直接输出。 |
| 140 | `dp/submask` 只导出 `for_each_submask`。求 `min_partition_cost` 单独取 `dp/partition_cost`。 |
| 143 | `Unicyclic(g)` 的分量、环序、父亲和剥叶顺序仍可读。正常版求独立集时只读权数组，不会改它。优化版按值接收，若不再使用原数组可传 `move(w)`。 |
| 145 | `DynamicIndependentSet(g,w)`、`set(u,w)` 和 `best()` 不变。不用另抄通用的 Hld。 |

## 数学

| 原编号 | 迁移和适用条件 |
|---|---|
| 150 | `Sieve(n)` 的 `primes`、`min_prime` 两张表是 `vector<int32_t>`，不再有 `PrimeTable`。一定要 `vector<int>` 时自己复制一份，例如 `vector<int> p(s.primes.begin(),s.primes.end())`。因子和约数查询仍返回 `vector<int>`。 |
| 153 | 只求贝祖系数取 `math/exgcd`。求正解统计取 `math/positive_solutions`，它同时带入 `exgcd`。 |

## 线性代数

| 原编号 | 迁移和适用条件 |
|---|---|
| 160 | `XorBasis` 的方法不变，`kth(k)` 的 k 是 `int`。直接读行时，正常版读 `p[b]`，它是最高位为 b 的那一行，0 表示没有。优化版读 `row[0..rank)`，按最高位从低到高排。两版里每一行的最高位都只在本行出现。 |
| 161、162 | 图上只求最大游走异或值，取 `linear_algebra/xor_walk` 即可。边表改成 `vector<array<int,3>>`，每条边是 `{u,v,w}`，结果仍是 `optional<u64>`。它自带线性基，要单独使用线性基时另取 `linear_algebra/xor_basis`。区间接口不变。 |
| 163 | `WideXorBasis(bits)` 仍接收低位字在前的数组，长度必须正好是 `(bits+63)/64` 个字，代码不检查。内部各行长度可以不同，按插入顺序保留。 |

## 杂项

| 原编号 | 迁移方法 |
|---|---|
| 166 | `misc/fractional` 导出 `max_ratio`，按值接收整数对数组，不保留原数组时可传 `move(a)`。求 `min_ratio_route` 单独取 `misc/ratio_route`。 |
| 167 | 实数极大化 `argmax_real` 取 `misc/ternary_search`，整数极小化 `argmin_int` 单独取 `misc/argmin_int`。 |
| 178 | `bitset_closure<N>(g)` 的 N 是点数上界，保留 1 起点、零步可达和第 0 行全零。它用到 GNU libstdc++ 才有的 `_Find_first`、`_Find_next`。每行是 `bitset<N+1>`，占的内存随 N 增长。 |
| 179 | 位号从 0 起，负移位反向。保留 `window(i)` 的两端补零、`find_next(i)` 严格大于 i、无解等于位宽。读写的位号必须在范围内，两个位集运算时宽度必须相同，代码不再检查，也不抛异常。第 i 位存在 `w[i/64]` 的第 `i%64` 位。 |
