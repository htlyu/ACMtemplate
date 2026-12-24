# 维护说明

此仓库的算法实现位于 `algo/<分类>/<名称>.hpp`。公共环境只在 `template.cpp` 的 `void solve()` 前维护一次，`make sync` 同步测试用的 `contest.hpp`。算法头、手册条目和默认粘贴输出省略公共环境。整题 `examples/*.cpp`、`make demo` 与 `make paste FULL=1` 保留完整的单文件程序。使用 GNU++20，普通整数用 `#define int long long`，主函数用 `signed main()`。

- 修改算法时编辑同名头文件最后一个保护块。组合模板前面各块以及例题中 `// 主程序` 之前的实现由 `make sync` 同步，内嵌关系记录在 `tools/parts.txt`。
- 在 `docs/<分类>.tsv` 维护说明和最小调用，在 `docs/notes.tsv` 维护补充推导，在 `tests/*.cpp` 维护回归与对拍。修改手册调用时也要核对 `tests/sample_checks.tsv` 中的期望输出或结果条件，必要操作放在断言外。旧代码的落点见 `docs/migration.tsv`。
- 改动已收录的实现时，核对 `docs/research.tsv` 的原编号、入口和接口变更。对拍、候选重放和计时存档各自独立，见 [实验方法](docs/experiments/method.md)。实验页用 `make research` 更新、`make research-check` 核对。
- 执行 `make sync`、`make format`、`make docs`、`make check` 和 `make docs-check`。Markdown 和 PDF 由工具生成，排版入口为 `Algorithm-template.tex`。
- 保留独立 Python 指南和参考资料原文。构建依赖与故障定位见 [编译指南](COMPILE_GUIDE.md)。
