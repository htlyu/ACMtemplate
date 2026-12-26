# 在 Linux 上构建和验证

可直接下载 [PDF](Algorithm-template.pdf) 或查阅 [Markdown](Algorithm-template.md)。将[算法片段](algo/) 放在[公共环境](Algorithm-template.md#公共环境)之后，或直接编译[单文件整题](examples/)。评测机只需带 GNU 标准库的 GNU++20 编译器。

## 准备环境

以下命令在仓库根目录执行。测试工具使用 Python 3.10 及以上版本的标准库，本地验证过 GCC 13 和 15。Ubuntu 24.04 的开发环境可按下列步骤准备。

```sh
sudo apt-get update
sudo apt-get install -y g++ make python3 python3-venv coreutils time
python3 -m venv .build/venv
.build/venv/bin/python -m pip install clang-format==21.1.8
export CLANG_FORMAT="$PWD/.build/venv/bin/clang-format"
```

只用 `make test`、`make stress`、`make sanitize`、`make bench` 和导出命令时，可跳过虚拟环境与 clang-format。若已有对应版本，也可设置 `CLANG_FORMAT=clang-format-21`。生成 PDF 另需 XeLaTeX、中文字体与 Poppler。

```sh
sudo apt-get install -y --no-install-recommends \
    texlive-xetex texlive-lang-chinese texlive-lang-cjk texlive-latex-extra \
    texlive-fonts-recommended fonts-lmodern fonts-noto-cjk fonts-dejavu-core poppler-utils
make docs
make docs-check
```

`make docs` 先从源码生成 `.build/docs/manual.tex`，再以 [Algorithm-template.tex](Algorithm-template.tex) 为入口编译，禁用 shell escape。正文使用 Noto Sans CJK SC、DejaVu Sans 与 DejaVu Sans Mono，无需额外的 Python 高亮包。工具会等待交叉引用稳定，检查缺字、溢出、纸张、页眉和书签。核对章书签与首项落点，确认短示例没有跨栏。再分栏提取 PDF 中的代码，忽略阅读器重建的空白后逐段对照源码。编译日志在 `.build/docs/pass-*.log`。

手册生成后也会更新 [ACMtemplate.html](ACMtemplate.html)，由 `make docs-check` 一并核验。只更新离线索引时运行 `make offline`，不需要安装 TeX。

## 复制、组合与提交

```sh
make demo NAME=graph/dinic > /tmp/demo.cpp
g++ -std=gnu++20 -O2 -Wall -Wextra /tmp/demo.cpp -o /tmp/demo
/tmp/demo
make paste NAME="tree/hld tree/lca_rmq" FULL=1 > /tmp/solve.cpp
make submit FILE=examples/offline_kth.cpp > /tmp/submit.cpp
g++ -std=gnu++20 -O2 /tmp/submit.cpp -o /tmp/submit
/tmp/submit < examples/offline_kth/1.in
```

`make paste` 接受相对 `algo/` 的名称，允许带 `.hpp`。工具按[内嵌关系](tools/parts.txt) 展开并去重，默认只输出算法，粘贴在 [template.cpp](template.cpp) 的 `solve()` 前即可。`FULL=1` 带上公共环境和比赛入口。`make demo` 带上公共环境和手册中的最小主函数。`make submit` 先核对内嵌代码，再原样输出指定的单文件例题。

公共环境只写一次，见 PDF 目录左下角和 Markdown 开头。PDF 中点击目录项可跳到对应条目，点击组合模板的英文名可跳到本体，点击说明里引用的编号可跳到那个模板。归类与具体接口调整见[对照页](docs/experiments/interfaces.md)。直接复制多个原始头文件时，保留各段的保护宏。手册中省略了组合保护，可通过 `make paste` 一次导出多个算法。PBDS 片段在引入额外系统头时自动保存并恢复 `int` 宏。

## 回归、对拍与排错

```sh
make test JOBS=3
make stress ROUNDS=1000
make sanitize SAN_JOBS=2 SAN_ROUNDS=1000
make bench
make check
```

- `make print-check` 用 Poppler 从仓库内的 PDF 读回公共环境和逐篇代码，核对行序后才编译运行。字面量保留原文，非字面量允许连续对齐空格合并。按依赖去重后另跑组合断言。只想核对回读内容可用 `python3 tools/print_check.py --extract`。
- `make headers` 逐份拼接公共环境、原始头文件或手册片段以及最小调用，分别编译运行。独立运行时对照 [tests/sample_checks.tsv](tests/sample_checks.tsv) 中的 JSON 字符串逐字检查标准输出，保留末尾换行。两种组合程序还会在示例作用域末尾检查表中的 C++ 条件。比赛主文件另测。独立检查不使用本地包含路径、预编译头或测试框架补齐定义。`make examples` 只编译并运行单文件例题。
- `make test` 先执行 Python 工具测试。默认跑全部头文件、每组 5 轮的 C++ 回归测试、`LOCAL` 调试开关和全部整题。`make stress` 与 `make sanitize` 默认对每个随机组各跑 1,000 轮。安全检查同时跑整题。
- `JOBS` 控制常规编译并行度，`SAN_JOBS` 控制带检测器的编译并行度。内存不足时将两者调到 1。可指定 `CXX=g++-13`、`PYTHON=python3` 或 `XELATEX=xelatex`。测试附加编译参数用 `ACM_CXXFLAGS`。测试编译最后加 `-UNDEBUG`，保留断言内的实际操作。
- 常规和安全检查的缓存分目录保存。源码、本地依赖、编译器版本或编译参数改变后会重编译。`make clean` 清理这些缓存、临时排版和基准文件，保留失败记录与已生成的手册。
- `make check` 先核对格式与文档，再跑全量测试、对拍、安全检查、基准和文档生成。想跑全库时应清除 `TEST` 和 `GROUP` 筛选条件。

单项调试可以按文件或按随机组选择。每轮重新用 `SEED + i` 初始化随机引擎，i 从 0 起，默认起始种子为 20261224。

```sh
make stress TEST=graph_flow ROUNDS=100
make stress GROUP=graph_vertex_cut SEED=20261224 ROUNDS=1
make sanitize GROUP=graph_vertex_cut SEED=20261224 SAN_ROUNDS=1
./run.sh examples/offline_kth
```

失败记录在 `.build/failures/<测试名>.txt`，首行为可从根目录执行的重放命令。随机组会记录组名、种子、主动登记的输入和可用的诊断信息。`CHECK` 失败时还输出通过 `rnd` 生成的随机数。崩溃或超时后可从最后写入的组和种子重放。独立生成器、参考程序及构造校验器的用法见[赛场速查](docs/contest.md#对拍与合作)。

## 维护一份算法

1. 在 `algo/<分类>/<名称>.hpp` 最后一个同名保护块中编辑算法本体。以 Dinic 为例，保护宏是 `ACM_GRAPH_DINIC`。保留末尾的 `#endif`。公共环境只需维护 [template.cpp](template.cpp) 中 `void solve()` 之前的部分，`make sync` 会同步测试用的 `contest.hpp` 及整题。
2. 若需要内嵌其他实现，在 `tools/parts.txt` 中登记一行，先写当前名称，再依次写直接用到的名称。例题行以完整的 `examples/名称.cpp` 开始。例题的题意注释和 `// 主程序` 后面的代码由人维护，中间的算法由 `make sync` 更新。
3. 在 `docs/<分类>.tsv` 维护 9 个制表符分隔的字段，依次为文件名去掉扩展名、标题、原代码块编号、干什么用、快慢、注意、怎么调用、原理和最小主函数体。多个编号用逗号连接，新增算法填 `-`。说明用字面量 `\n` 分条，最小调用用它表示换行，工具会补上 `signed main()` 和缩进。可在 `docs/notes.tsv` 写补充说明。优化版单独占一行，紧跟在正常版后面。常考的模板再到 `docs/pick.tsv` 加一行题面说法。
4. 在 `tests/*.cpp` 中直接包含并测试模板。用固定输入覆盖边界和退化情况，适合对拍时增加名称唯一的 `stress("组名", ...)`，对照独立朴素解。新例题在同名目录中配齐至少两组 `.in`、`.out`，多解题增加接收两个文件路径的 `checker.py`。
5. 执行下列流程。格式工具只用 clang-format，导出器按完整保护块拼接实现。修改后的手册与迁移表会从同一份源码再生成。

```sh
make sync
make format
make docs
make check
make docs-check
```

[迁移清单](docs/migration.tsv)保留原 229 个代码块的行号、落点、审查说明和验收范围。手册、迁移索引、例题索引与 `docs/manual.sha256` 均由工具生成。`make docs-check` 无需 TeX，可离线比较生成内容、排版输入和 PDF 的 SHA-256 指纹。不同的字体或 TeX 版本可能改变分页与文件字节，更新后请一并保存 PDF 和指纹。

## 性能记录

`make bench` 在 Linux 上逐个运行独立进程，输出到 `.build/bench/results.md`。同一组实现须得到相同的校验值。需要更新[仓库的实测表](docs/benchmarks.md)时，在系统负载较低时运行下列命令。

```sh
python3 tools/bench.py --repeat 6 --record
```

计时包括构造输入、预处理与操作，峰值内存取进程的 `VmHWM`。代码规模分别统计算法本体、粘贴片段和带组合保护的原始头文件，均省去公共环境和主函数。

## 复核逐项优化

[历史选型记录](docs/research.tsv)以原 179 份模板为索引。[实验方法](docs/experiments/method.md)说明当时怎样运行候选和记录结果。

当前公共环境比历史快照多了 `const int inf = 4e18;`。旧清单还有已删除或改名的路径，且仓库缺少 `bench/compare/results.json.xz` 和选型汇总页。因此 `make research-check` 目前无法通过。日常验证用 `make test`、`make stress`、`make sanitize` 和 `make print-check`。整题记录可单独核对，命令如下。

```sh
python3 tools/problems.py --list
make problems GROUPS="splay recent" ROUNDS=1000
python3 tools/problems.py --check
```

以下是历史实验的命令。涉及缺失快照的操作需要先找回对应版本的资料。

```sh
make research-check
python3 tools/compare.py --history 123 123h 123k
python3 tools/compare.py --study pilot-sa --show proposed 123
make compare IDS="123 123h 123k"
make trace IDS="123 123h 123k"
python3 tools/verify.py --list
make verify GROUPS="budget-released interval-roots"
```

- `make research-check` 校验各份实际导出、迁移记录、程序及负载指纹、逐字记录和实验页。使用与格式化相同的 clang-format 版本。重新计时整题还需 Linux 的 `/usr/bin/time`。
- `make verify` 重放存档中的独立真值和候选程序，先跑常规版，再跑带 ASan 与 UBSan 的版本。部分极限组在检测器下缩量。完整历史实验按 Linux x86-64 与 GNU 工具链重放，部分程序会读取 /proc/self/status、向 /dev/full 试写、设置 RLIMIT_AS 或使用 __float128 与 80 位 long double。主线回归仍以当前头文件为准。
- `make problems` 启动实际整题程序对照外部真值。省略 `GROUPS` 表示全部。可用 `python3 tools/problems.py --sanitize --rounds 20` 检查带消毒器的整题程序。
- 实验脚本按 Linux 环境实现。正式测量会固定 CPU，等待共享锁内的编译和验证工作结束。手动启动其他编译、跑分或虚拟机前先等测量结束。缺省命令只写入 `.build`，加 `--record` 才更新复测存档。核对基线和当前接口后，按[方法页](docs/experiments/method.md)重新生成相应记录和页面。
