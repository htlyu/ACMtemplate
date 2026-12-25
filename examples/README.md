# 完整例题

共 95 个 GNU++20 单文件程序。头部注释说明输入输出。将整份源文件交给编译器即可。带校验器的题按合法性与目标值判定，允许不同的正确构造。

```sh
g++ -std=gnu++20 -O2 graph_antichain.cpp -o /tmp/antichain
/tmp/antichain < graph_antichain/1.in
```

| 整题 | 题意与接口 | 测试输入 | 判定方式 |
|---|---|---:|---|
| [data_structure_affine](data_structure_affine.cpp) | 动态树路径仿射更新。输入 n,q 和树的 n-1 条边，点权初始为 1，模 51061。+ x y v 路径加，&#42; x y v 路径乘，/ x y 查询和，- x y u v 将边 xy 换为 uv。 | [2](data_structure_affine/) | 对照输出 |
| [data_structure_assign](data_structure_assign.cpp) | 初始 n 天均为工作日，读 q 次 l r t。t 为 1 设为休息日，2 设为工作日。每次修改后输出剩余工作日数（CF915E）。 | [2](data_structure_assign/) | 对照输出 |
| [data_structure_beats](data_structure_beats.cpp) | 区间最值操作（洛谷 P6242）。输入 n,q、数组和 q 次 op l r [v]。1 加 v，2 逐项取 min，3 查询区间和，4 查询最大值，5 查询历史最大值。 | [3](data_structure_beats/) | 对照输出 |
| [data_structure_cards](data_structure_cards.cpp) | 输入 n,p,q,r 及 n 张牌的三元属性。候选牌各属性为从 1 到对应上界的整数。输出能够对每张已知牌都至少有两项严格更大的候选牌数。 | [2](data_structure_cards/) | 对照输出 |
| [data_structure_color_paths](data_structure_color_paths.cpp) | 输入 n、颜色数组（值域 1..n）及树的 n-1 条边。逐行输出每种颜色至少出现一次的无向简单路径数，包含单点路径。 | [2](data_structure_color_paths/) | 对照输出 |
| [data_structure_dictionary](data_structure_dictionary.cpp) | 同义词与反义词（CF766D）。读 n,m,q、n 个单词和 m 个断言，输出是否接受。1 表示同义，2 表示反义。随后 q 次询问每对词的关系，未知输出 3。 | [2](data_structure_dictionary/) | 对照输出 |
| [data_structure_dot](data_structure_dot.cpp) | 输入 q 次 x y a b。每次先插入点 (x,y)，再输出所有已有点中最大的 aX+bY。 | [2](data_structure_dot/) | 对照输出 |
| [data_structure_edge_product](data_structure_edge_product.cpp) | 输入 n,q 和 q 个森林操作，初始均为孤点。A x y 连接两点，Q x y 输出删除已有边后两侧连通块的大小乘积。 | [2](data_structure_edge_product/) | 对照输出 |
| [data_structure_food_chain](data_structure_food_chain.cpp) | 食物链（洛谷 P2024）。输入 n,k 和 k 句 t x y，t=1 同类、t=2 前者吃后者。编号越界或与此前真话矛盾即为假，输出假话数。 | [2](data_structure_food_chain/) | 对照输出 |
| [data_structure_historical_max](data_structure_historical_max.cpp) | 输入 n、数组、操作数 q 和操作。P l r v 区间加，C l r v 赋值。Q l r 查询当前最大值，A l r 查询历史最大值。 | [2](data_structure_historical_max/) | 对照输出 |
| [data_structure_history](data_structure_history.cpp) | 输入 n,q、数组和 q 次操作。C l r d 区间加并推进时间，B t 回退并丢弃后续。Q l r 查询当前区间和，H l r t 查询时刻 t 的区间和，初始时刻为 0。 | [2](data_structure_history/) | 对照输出 |
| [data_structure_jump](data_structure_jump.cpp) | 输入 n,q、正跳距数组与操作。0 i v 修改跳距，1 i 询问从 i 跳出数组的次数。每步从 i 到 i+a[i]，下标从 1 开始。 | [2](data_structure_jump/) | 对照输出 |
| [data_structure_lca](data_structure_lca.cpp) | 输入 n,q 和 q 条操作，初始均为孤点。link x y 将另一个树的根 x 接到 y 下。cut x 断开父边，lca x y 输出当前根下的最近公共祖先，不连通为 0。 | [2](data_structure_lca/) | 对照输出 |
| [data_structure_lct_xor](data_structure_lct_xor.cpp) | 动态树（洛谷 P3690）。输入 n,q、点权及操作 op x y。0 查询连通路径异或，1 连边，2 断边，3 将 x 点权改为 y。非法连边和断边忽略。 | [2](data_structure_lct_xor/) | 对照输出 |
| [data_structure_mass_change](data_structure_mass_change.cpp) | 区间批量替换。输入 n、数组、操作数 q 及 q 个四元组 l r x y。将 [l,r] 中所有 x 替换成 y，最后输出数组。 | [2](data_structure_mass_change/) | 对照输出 |
| [data_structure_modes](data_structure_modes.cpp) | 子树众数（CF600E）。输入 n、颜色数组（值域 1..n）及 n-1 条边。输出以 1 为根时各子树出现次数最多的所有颜色编号之和。 | [2](data_structure_modes/) | 对照输出 |
| [data_structure_powers](data_structure_powers.cpp) | 输入 n,q、数组和操作，位置从 1 开始。I p v 在 p 前插入（长度加一为末尾），D p 删除，R p v 赋值。Q l r k 求区间内 a[i]&#42;(i-l+1)^k 之和。0≤k≤10，保证全部十阶以内的中间结果在 i128 内。 | [2](data_structure_powers/) | 对照输出 |
| [data_structure_queue](data_structure_queue.cpp) | 银河英雄传说（洛谷 P1196）。初始 30000 个单点队列，读操作数和操作。M x y 将 x 所在队列接到 y 所在队列后，C x y 输出相隔人数，异队为 -1。 | [2](data_structure_queue/) | 对照输出 |
| [data_structure_range_components](data_structure_range_components.cpp) | 输入 n,m,q,t、m 条无向边和 q 次 l r。输出仅取编号 [l,r] 的边时的连通块数。若 t&gt;0，两端点先按 (原值+上次答案)%m+1 解码，初始答案为 0。 | [2](data_structure_range_components/) | 对照输出 |
| [data_structure_reverse](data_structure_reverse.cpp) | 输入 n,q 和 q 个区间 [l,r]，依次翻转初始排列 1..n，输出最终排列。 | [2](data_structure_reverse/) | 对照输出 |
| [data_structure_sequence](data_structure_sequence.cpp) | 输入 n,q 及对全零数组的 q 次操作。1 l r v 区间加，2 l r 翻转，3 l r 求最大值。 | [2](data_structure_sequence/) | 对照输出 |
| [data_structure_subarray_minimum](data_structure_subarray_minimum.cpp) | 读 n,q、长度为 n 的数组和 q 个闭区间 [l,r]。逐行输出询问区间内所有非空子数组的最小值之和。 | [2](data_structure_subarray_minimum/) | 对照输出 |
| [data_structure_subtract](data_structure_subtract.cpp) | 输入 k,q、k 个非负整数和 q 个正数 c。每轮对所有不小于 c 的数减去 c 一次。按初始顺序输出每个数参与减法的次数。 | [2](data_structure_subtract/) | 对照输出 |
| [data_structure_suffix_cover](data_structure_suffix_cover.cpp) | 输入 n,q、数组和 q 个 l r x y。g(i,j) 为含 [i,j] 全部不同值的最短后缀左端点。i&gt;j 时 g 为 0，输出 i 在 [l,r] 且 j 在 [x,y] 时 g 之和。 | [2](data_structure_suffix_cover/) | 对照输出 |
| [data_structure_unique](data_structure_unique.cpp) | ABC346G。输入 n 和数组，输出至少有一个值恰好出现一次的非空子数组个数。 | [2](data_structure_unique/) | 对照输出 |
| [data_structure_width](data_structure_width.cpp) | 输入 n,m 和 m 条无向带权边 u v w，输出生成树最大边权与最小边权之差的最小值。无生成树时输出 -1。 | [2](data_structure_width/) | 对照输出 |
| [data_structure_xor](data_structure_xor.cpp) | 区间异或和（CF1074D）。读 q 次操作。1 l r x 记录异或和，2 l r 查询，未知为 -1。参数均与上次答案异或后解码，初始答案为 0，-1 时改用 1。 | [2](data_structure_xor/) | 对照输出 |
| [dp_choose](dp_choose.cpp) | 读 n 组 (a,b)，依次输出选 1..n 项时 sum(a) - max(b) 的最大值。 | [2](dp_choose/) | 对照输出 |
| [dp_dice](dp_dice.cpp) | 双六棋。读终点 n、最大步长 m 和 n+1 位棋盘，输出字典序最小的最短走法或 -1。 | [4](dp_dice/) | [校验器](dp_dice/checker.py) |
| [dp_flips](dp_flips.cpp) | 读 n、k 和 k 个按时间排列的可翻面闭区间，两面各煎 n 单位时间。输出 Full 与最少翻面数。无法均分时间时输出 Hungry。 | [3](dp_flips/) | 对照输出 |
| [dp_layout](dp_layout.cpp) | 读 n、目标长度 L 与 n 个非负长度，把序列分成若干非空连续段。最小化每段长度和与 L 的差的平方之和，输出最小代价。保证答案和计算过程都在 long long 内。 | [5](dp_layout/) | 对照输出 |
| [dp_pairs](dp_pairs.cpp) | 读 n、k 和数组，分为 k 个非空连续段，输出段内相等元素对总数的最小值。 | [3](dp_pairs/) | 对照输出 |
| [dp_party](dp_party.cpp) | 动态树上最大权独立集。读 n、q、初始点权和 n-1 条无向边。随后 q 次将点 u 的权值改为 w，每次修改后输出最优值，允许空集。初始和各次最优值需在有符号 64 位内。 | [3](dp_party/) | 对照输出 |
| [dp_reroot](dp_reroot.cpp) | 读 n、点权和 n-1 条无向边。任选根，输出各点到根的距离加权和的最大值。 | [2](dp_reroot/) | 对照输出 |
| [dp_schedule](dp_schedule.cpp) | 读 n、启动时间 s 与 n 对 (耗时, 非负费用系数)。按顺序分批完成任务。每批的完成时刻乘以本批费用系数之和，求最小总费用。时间、启动时间允许有符号。保证答案和计算过程都在 long long 内。 | [5](dp_schedule/) | 对照输出 |
| [graph_antichain](graph_antichain.cpp) | 读 n m 和 m 条 DAG 有向边。输出最大反链大小和两行长度 n 的 01 串，分别表示一组最优方案和所有最优方案的并集。 | [3](graph_antichain/) | [校验器](graph_antichain/checker.py) |
| [graph_assignment](graph_assignment.cpp) | 最大权完美匹配。读两侧点数 n、边数 m 和 m 条边 (左点,右点,权)。重边取最重。无解输出 Impossible，否则输出总权及右侧每个点匹配的左点。 | [3](graph_assignment/) | [校验器](graph_assignment/checker.py) |
| [graph_balanced](graph_balanced.cpp) | 读偶数 n 与两张 n 阶权值表。每张表恰好选用 n/2 行，输出最大完美匹配权。 | [2](graph_balanced/) | 对照输出 |
| [graph_block_paths](graph_block_paths.cpp) | 读 n m q、n 个点权及 m 条无向边。C u w 修改点权，A u v 求所有简单路径上出现的最小点权，M u v 求必经点数（含端点）。不连通时分别输出 NA 和 0。 | [2](graph_block_paths/) | 对照输出 |
| [graph_cactus](graph_cactus.cpp) | 读 n m q、m 条无向非负权仙人掌边和 q 对点。每行输出最短距离，不可达输出 -1。 | [2](graph_cactus/) | 对照输出 |
| [graph_candies](graph_candies.cpp) | 糖果。读 n m 和 m 个条件 (k,a,b)，k 为 1..5 分别要求 a =、&lt;、&gt;=、&gt;、&lt;= b。每人至少一颗，求最少总数，矛盾时输出 -1。 | [3](graph_candies/) | 对照输出 |
| [graph_circulation](graph_circulation.cpp) | 读 n m 和 m 条有向边 (u,v,下界,上界)。求无源汇可行流。输出 YES 及每条边的实际流量，或在无解时输出 NO。 | [3](graph_circulation/) | [校验器](graph_circulation/checker.py) |
| [graph_colored_matching](graph_colored_matching.cpp) | 读 n m 及 m 条无自环边 (u,v,颜色,非负权值)。选边构成匹配，未选的同色边也各成匹配。输出 Yes、最小的最大选边权值、数量和边号，空集权值为 0。无解输出 No。 | [3](graph_colored_matching/) | [校验器](graph_colored_matching/checker.py) |
| [graph_coprime_cards](graph_coprime_cards.cpp) | ABC210F。读 n 和每张卡片正反面的正整数，能否每张选一面使所选数两两互质。 | [3](graph_coprime_cards/) | 对照输出 |
| [graph_cyclic_words](graph_cyclic_words.cpp) | 读 n m 及两组各 n 个长度 m 的串。各组独立重排并拼接，要求两个结果循环同构。输出两行排列，无解输出 -1。用后缀 LCP 精确比较片段，避免哈希碰撞。 | [4](graph_cyclic_words/) | [校验器](graph_cyclic_words/checker.py) |
| [graph_euler](graph_euler.cpp) | 欧拉回路。读类型（1 无向，2 有向）、n、m 和 m 对端点。无解输出 NO，否则输出 YES 和依次经过的边号，负数表示逆向经过无向边。 | [5](graph_euler/) | [校验器](graph_euler/checker.py) |
| [graph_grid_game](graph_grid_game.cpp) | 读 n m 和由 .、# 组成的棋盘。先手放子，之后轮流走向相邻且没到过的空格。无法行动者输。输出 WIN 和所有必胜放子坐标，否则输出 LOSE。 | [3](graph_grid_game/) | 对照输出 |
| [graph_group_sat](graph_group_sat.cpp) | 读 n m k 和 m 对点，每对至少选一个。再读 k 组点（数量及编号），每组至多选一个。存在方案输出 TAK，否则输出 NIE。 | [3](graph_group_sat/) | 对照输出 |
| [graph_lis](graph_lis.cpp) | SDOI2014 LIS。读 T，多测每组给 n 及三列序列 a、正删除代价 b、优先级 c。求使严格 LIS 长度下降的最小代价，等价时优先删除 c 较小的项。输出代价、删除数量和升序下标。要求各组代价总和小于 inf。 | [2](graph_lis/) | [校验器](graph_lis/checker.py) |
| [graph_minimum_ones](graph_minimum_ones.cpp) | 读 n m 和 m 个限制 (l,r,k)，要求区间 [l,r] 至少有 k 个 1。输出满足所有限制且 1 最少的长度 n 二进制序列，无解输出 -1。 | [3](graph_minimum_ones/) | [校验器](graph_minimum_ones/checker.py) |
| [graph_necklace](graph_necklace.cpp) | CF1361C。读 n 对 20 位非负整数，每对已有连线，再两两配对成环。最大化所有新连线两端相同的低位数 k。输出 k 及依次经过的 2n 个珍珠编号。 | [3](graph_necklace/) | [校验器](graph_necklace/checker.py) |
| [graph_negate](graph_negate.cpp) | 读 n m k 和 m 条非负有向边，允许至多 k 次把一次过边费用取反。输出 1 到 n 的最低费用，不可达输出 IMPOSSIBLE。 | [4](graph_negate/) | 对照输出 |
| [graph_neighbors](graph_neighbors.cpp) | 读 n 和两列长度 n-1 的序列 b、c，分别为相邻数的最小值、最大值，两列同步打乱。输出任意可行的原数组，无解输出 -1。 | [4](graph_neighbors/) | [校验器](graph_neighbors/checker.py) |
| [graph_replacement](graph_replacement.cpp) | 读 n m q、m 条无向非负边和 q 次独立修改 (边号,新权)。输出 1 到 n 的距离。新权 -1 表示临时删边，不可达输出 -1。 | [3](graph_replacement/) | 对照输出 |
| [graph_residues](graph_residues.cpp) | 读 n l r 和 n 个非负整数。统计 [l,r] 中能写成这些数的非负整数组合的数。 | [3](graph_residues/) | 对照输出 |
| [graph_segment_paths](graph_segment_paths.cpp) | CF786B。读 n q s，三种操作分别读 1 u v w、2 u l r w、3 v l r w。从点 u 到点 v、从 u 到区间、从区间到 v 加非负有向边，输出源点 s 到各点的距离。 | [2](graph_segment_paths/) | 对照输出 |
| [graph_shortest_tree](graph_shortest_tree.cpp) | CF545E。读 n m、m 条无向非负边和源点 s，输出最短路径树最小边权和及边号。不连通时只覆盖源点可达的点。两条反向弧必须保留同一输入编号。 | [3](graph_shortest_tree/) | [校验器](graph_shortest_tree/checker.py) |
| [graph_spaced_cover](graph_spaced_cover.cpp) | 读 n m 和 m 条无向边，最大化一个点覆盖内的最小编号差。只选一个点时差为 n。 | [4](graph_spaced_cover/) | 对照输出 |
| [linear_algebra_range](linear_algebra_range.cpp) | 读 n、q、非负数组和 q 个闭区间。每个区间任选若干元素，输出最大异或和。 | [2](linear_algebra_range/) | 对照输出 |
| [linear_algebra_walk](linear_algebra_walk.cpp) | 读 n、m 与 m 条无向带权边 (u,v,w)，0 ≤ w &lt; 2⁶³。输出 1 到 n可重复走边的最大异或和，不可达输出 -1。 | [3](linear_algebra_walk/) | 对照输出 |
| [math_diophantine](math_diophantine.cpp) | 读 T 组 a,b,c，求 ax+by=c，a、b 为正。无整数解输出 -1。有正整数解时输出数量与 x、y 的最小值和最大值，否则输出 x、y 各自的最小正值。 | [2](math_diophantine/) | 对照输出 |
| [misc_construct](misc_construct.cpp) | 读 n、m，构造和为 m 的 n 个正整数。无解输出 -1。 | [4](misc_construct/) | [校验器](misc_construct/checker.py) |
| [misc_fractional](misc_fractional.cpp) | 读 n、L 以及各站的位置与正收益 (x,b)。从 0 站开始，只能走向编号更大的站。每趟路费为 sqrt(abs(x[i]-x[j]-L))，输出总路费与收益之比最小的到达路线。 | [5](misc_fractional/) | [校验器](misc_fractional/checker.py) |
| [misc_ordered](misc_ordered.cpp) | 读操作数 n 和 n 组 (op,x)。1 插入、2 删除一个、3 查排名、4 查第 x 小、5 前驱、6 后继。删除不存在的值不改变集合，查询无解输出 None。 | [2](misc_ordered/) | 对照输出 |
| [misc_subset](misc_subset.cpp) | 读 n、容量 m 以及 n 个有符号重量，求总重量不超过 m 的子集个数。 | [5](misc_subset/) | 对照输出 |
| [offline_colors](offline_colors.cpp) | 数颜色。读 n、m、初始颜色和 m 条操作，R p c 染色，Q l r 求不同颜色数。 | [2](offline_colors/) | 对照输出 |
| [offline_kth](offline_kth.cpp) | 动态区间第 k 小。读 n、m、初始数组和 m 条操作，C p v 赋值，Q l r k 查询。 | [2](offline_kth/) | 对照输出 |
| [offline_product](offline_product.cpp) | 读 n、q、非负数组及 q 个闭区间，输出每个区间中 数值 × 出现次数 的最大值。 | [2](offline_product/) | 对照输出 |
| [offline_tree_colors](offline_tree_colors.cpp) | 树上数颜色。读 n、q、点颜色、n-1 条无向边和 q 对端点，输出路径上不同颜色数。 | [2](offline_tree_colors/) | 对照输出 |
| [string_bitset](string_bitset.cpp) | CF914F。读小写串和 q 个操作。1 i c 修改字符，2 l r t 查询 t 在闭区间 [l,r]中的出现次数。输入下标从 1 开始，模板中统一换成从 0 开始的半开区间。 | [2](string_bitset/) | 对照输出 |
| [string_borders](string_borders.cpp) | 读 n 行 x,a,b，解码当前符号为 (x+ans) mod n。对每个非空 border（含整串）将 a 乘上该 border 作为后缀的起点权值 b 并累加到 ans，逐行输出，要求中间值可存入 i128。 | [2](string_borders/) | 对照输出 |
| [string_documents](string_documents.cpp) | CF666E。读文本、m 个文档和 q 条询问 l,r,i,j（从 1 起的闭区间）。在文档 l..r 中寻找文本子串 i..j 出现最多的文档，输出最小编号和出现次数。 | [2](string_documents/) | 对照输出 |
| [string_double](string_double.cpp) | 读 n 和小写字符串，输出由两个相同的非空偶回文串拼成的最长子串长度。 | [2](string_double/) | 对照输出 |
| [string_dynamic_aho](string_dynamic_aho.cpp) | CF710F。读 q 次在线操作，1 s 增加，2 s 删除，3 t 输出所有模式在 t 中的出现次数和。 | [2](string_dynamic_aho/) | 对照输出 |
| [string_minimax](string_minimax.cpp) | 读 n 个非负整数，输出在所有 x 中 max(a[i] XOR x) 的最小值。 | [2](string_minimax/) | 对照输出 |
| [string_neighbors](string_neighbors.cpp) | 读 n,q、无向树边和点权。操作 1 u 让 u 的所有邻点加一，2 u v 让 u 减去 v，3 u 输出所有邻点的异或和。本例的点权运算对 2^32 取模。 | [2](string_neighbors/) | 对照输出 |
| [string_pal_suffix](string_pal_suffix.cpp) | 读一个小写字符串。对每个前缀，输出它的非空回文后缀数量。 | [2](string_pal_suffix/) | 对照输出 |
| [string_partitions](string_partitions.cpp) | 读字符串，依次交替取最左、最右字符拼成新串。输出新串划分为若干非空偶回文串的方案数模 1000000007。 | [3](string_partitions/) | 对照输出 |
| [string_patterns](string_patterns.cpp) | 读 n 个模式串和一个文本串。输出至少出现一次的模式串编号数量，重复串分别计数。 | [2](string_patterns/) | 对照输出 |
| [string_positions](string_positions.cpp) | HEOI 2016 字符串。读 n,q 和主串。询问 a,b,c,d 均为从 1 起的闭区间端点。输出 s[c..d] 和 s[a..b] 的任意子串能取得的最大 LCP 长度。 | [2](string_positions/) | 对照输出 |
| [string_prefix](string_prefix.cpp) | 前缀函数询问。读主串和 q 个后缀，分别输出临时追加后各新位置的前缀函数值。 | [2](string_prefix/) | 对照输出 |
| [string_score](string_score.cpp) | 牛客 14055F 的可指定模数版本。读 L,q,mod,初始串。1 t 追加，2 删除末字符。初始和每次操作后，输出当前串与所有长 L 小写串的相同非空回文子串位置对数模 mod。 | [2](string_score/) | 对照输出 |
| [string_shortest](string_shortest.cpp) | CF963D。读文本、q 个询问 k,t，输出让 t 至少出现 k 次的最短子串长度或 -1。 | [2](string_shortest/) | 对照输出 |
| [string_subtree](string_subtree.cpp) | 读 n、点权以及节点 2..n 的父节点。每棵子树将点权加上到子树根的距离，对增量后的值求异或，再输出所有子树答案的和。每个加法结果须小于 2^32。 | [2](string_subtree/) | 对照输出 |
| [string_xor](string_xor.cpp) | 读 q 次操作。+ x 插入，- x 删除一次（不存在则忽略），? x 输出与 x 异或的最大值。初始集合为空，空集询问输出 -1。 | [2](string_xor/) | 对照输出 |
| [tree_best_root](tree_best_root.cpp) | 读 n 和一棵无根树，选根使不同构的有根子树种数最多。输出最小的最优根编号，哈希判等有碰撞概率。 | [2](tree_best_root/) | 对照输出 |
| [tree_colors](tree_colors.cpp) | 树上染色。读 n、树边和询问数，每次给 k,m、k 对起点和速度、m 个目标点。每轮按编号依次扩张，输出各目标点最终的颜色编号。 | [2](tree_colors/) | 对照输出 |
| [tree_cut](tree_cut.cpp) | 消耗战（洛谷 P2495）。读 n、带非负边权的树和询问数。每次给 k 个关键点，输出切断它们与根 1 的最小总费用。 | [2](tree_cut/) | 对照输出 |
| [tree_extra_leaf](tree_extra_leaf.cpp) | 读 n 和两棵大小分别为 n、n+1 的无根树。输出第二棵树中删除后与第一棵树同构的最小叶子编号，无解输出 -1。哈希判等有碰撞概率。 | [2](tree_extra_leaf/) | 对照输出 |
| [tree_hld](tree_hld.cpp) | 洛谷 P3384。读 n,m,root,mod、点权、树边。操作 1/2 为路径加/求和，3/4 为子树加/求和，输出查询值对 mod 的最小非负余数。 | [2](tree_hld/) | 对照输出 |
| [tree_journey](tree_journey.cpp) | NOI 2018 归程。每组读连通图的长度和海拔，再按上次答案解码起点、水位。车只能通过海拔严格高于水位的边，输出回到 1 的最短步行距离。 | [2](tree_journey/) | 对照输出 |
| [tree_mst](tree_mst.cpp) | 读 n,m 和 m 条带权无向边。输出最小生成树权值和，不连通输出 orz。 | [3](tree_mst/) | 对照输出 |
| [tree_pairs](tree_pairs.cpp) | 多组输入，每组读 n,k 和 n-1 条带权树边，遇 0 0 结束。每组输出路径权值和不超过 k 的无序异点对数量。 | [2](tree_pairs/) | 对照输出 |
| [tree_qtree](tree_qtree.cpp) | SPOJ QTREE。多组带边权的树，CHANGE i w 修改第 i 条边，QUERY u v 输出路径最大边权，空路径输出 0，DONE 结束当前组。 | [2](tree_qtree/) | 对照输出 |
| [tree_werewolf](tree_werewolf.cpp) | IOI 2018 狼人，改为 1 起点编号的标准输入。读 n,m,q、无向边和询问 s,t,l,r。从 s 只走编号 &gt;= l 的点，变身后只走编号 &lt;= r 的点到 t。每次输出 0 或 1。 | [2](tree_werewolf/) | 对照输出 |
