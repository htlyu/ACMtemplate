# 维护说明

此仓库的算法实现位于 `algo/<分类>/<名称>.hpp`。公共环境只在 `template.cpp` 的 `void solve()` 前维护一次，`make sync` 同步测试用的 `contest.hpp`。算法头、手册条目和默认粘贴输出省略公共环境。整题 `examples/*.cpp`、`make demo` 与 `make paste FULL=1` 保留完整的单文件程序。使用 GNU++20，普通整数用 `#define int long long`，主函数用 `signed main()`。

- 修改算法时编辑同名头文件最后一个保护块。组合模板前面各块以及例题中 `// 主程序` 之前的实现由 `make sync` 同步，内嵌关系记录在 `tools/parts.txt`。
- 有些模板有两份。`<名称>.hpp` 是正常版：课本写法，好懂好改，默认抄它。`<名称>_fast.hpp` 是优化版：不加命名空间，函数名和对外接口都与正常版一致，所以同一份程序里只能贴其中一份。两份都要保留，不许用一份替换另一份。`docs/<分类>.tsv` 里优化版紧跟在正常版后面，标题以“·优化版”结尾。改接口时两份一起改，`tests/fast_*.cpp` 负责互相对拍，那里先包含正常版，再把优化版包进测试专用的 `namespace fast`。
- 全库约定要一致：不带权边表 `vector<array<int, 2>>`，带权 `vector<array<int, 3>>` 存 `{u, v, w}`，边号从 1 数。参数顺序是 n、edges，再是起点终点。走不到或无解的最小费用返回 `inf`，最大值返回 `-inf`，没有的点号或编号返回 0，可能无解的方案返回 `optional`。线段树节点范围叫 L、R，询问范围叫 l、r。操作表里 `'Q'` 是询问，其他字母都是修改。
- 码风由 `.clang-format` 统一：大括号另起一行，缩进 2 个空格。`if`、`else`、`for`、`while` 后面只有一条普通短语句时写在同一行、不加大括号。一行最多一个控制语句，`for` 后面跟 `if` 或另一层 `for` 时换行。`bench/compare` 是历史实验存档，保持原格式。
- 按正常算法题的数据写代码：输入合法，n 到 10⁶ 左右，数的绝对值不超过 10⁹，答案在 `long long` 内。不写 `throw`、`assert` 和溢出检查，只有乘积真的会超过 `long long` 时才用 `i128`。
- 说明和注释写给刚学完 C++ 语法的新手。先说这份代码解决什么题，再说怎么调用。用短句，术语第一次出现时就地解释，常用术语收在[新手指南](docs/beginner.md)。限制、返回值和无解约定一条都不能省。
- 在 `docs/<分类>.tsv` 维护说明和最小调用，在 `docs/notes.tsv` 维护补充推导，在 `docs/pick.tsv` 维护“题面怎么说 → 用哪个模板”的速查表（手册第 2 页，只能占一页）。说明里引用别的模板时写反引号加文件名，编号由工具补。示例要用 `cout` 打印主要答案，不用 `assert`。说明里用字面量 `\n` 分条，函数名放在反引号里。在 `tests/*.cpp` 维护回归与对拍。修改手册调用时也要核对 `tests/sample_checks.tsv` 中的期望输出或结果条件，必要操作放在断言外。旧代码的落点见 `docs/migration.tsv`。
- 赛场脚本是 `run.sh`，由 `tests/test_run_script.py` 用真实编译器检查。它和 `docs/onsite.tsv` 的说明一起印在手册第 3 页，只能占一页。脚本要手抄，保持短小，输出只用英文。
- 改动已收录的实现时，核对 `docs/research.tsv` 的原编号、入口和接口变更。对拍、候选重放和计时存档各自独立，见 [实验方法](docs/experiments/method.md)。实验页用 `make research` 更新、`make research-check` 核对。
- 执行 `make sync`、`make format`、`make docs`、`make check` 和 `make docs-check`。Markdown 和 PDF 由工具生成，排版入口为 `Algorithm-template.tex`。
- 保留独立 Python 指南和参考资料原文。构建依赖与故障定位见 [编译指南](COMPILE_GUIDE.md)。
