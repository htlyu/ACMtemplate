"""手册、编译测试与迁移清单共用的元数据。"""

from dataclasses import dataclass
from pathlib import Path

from paste import ROOT, ALGO, source

DOCS = ROOT / "docs"
CATEGORIES = {
    "data_structure": "数据结构",
    "tree": "树",
    "graph": "图论",
    "string": "字符串",
    "dp": "动态规划",
    "math": "数论",
    "poly": "多项式",
    "linear_algebra": "线性代数",
    "geometry": "计算几何",
    "misc": "杂项",
}
BLOCKS = dict(zip(CATEGORIES, (71, 20, 47, 31, 17, 6, 0, 8, 0, 29), strict=True))


def rows(path: Path, size: int):
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        fields = line.split("\t")
        if len(fields) != size or not all(f.strip() for f in fields):
            raise ValueError(f"{path}:{number} 应有 {size} 个非空字段")
        yield fields


@dataclass(frozen=True)
class Entry:
    category: str
    stem: str
    title: str
    blocks: str
    purpose: str
    complexity: str
    limits: str
    interface: str
    idea: str
    usage: str

    @property
    def name(self):
        return f"{self.category}/{self.stem}"

    @property
    def path(self):
        return source(self.name)

    @property
    def ids(self):
        return [] if self.blocks == "-" else list(map(int, self.blocks.split(",")))


def catalog() -> list[Entry]:
    entries = [Entry(cat, *data) for cat in CATEGORIES for data in rows(DOCS / f"{cat}.tsv", 9)]
    paths = {entry.path for entry in entries}
    if len(paths) != len(entries):
        raise ValueError("目录中有重复模板")
    if uncovered := set(ALGO.rglob("*.hpp")) - paths:
        raise ValueError(f"以下模板缺少说明 {sorted(uncovered)}")
    return entries


def is_fast(entry):
    return entry.stem.endswith("_fast")


def by_version(entries):
    """正常版和优化版里的函数同名，不能写进同一份程序，分成两组。"""
    return [[e for e in entries if is_fast(e) == fast] for fast in (False, True)]


def migration(entries: list[Entry]):
    by_id = {}
    for e in entries:
        for i in e.ids:
            if i in by_id:
                raise ValueError(f"代码块 {i} 重复迁移")
            by_id[i] = e
    items = []
    for idx, (number, old, section, target, note, tests) in enumerate(
        rows(DOCS / "migration.tsv", 6), 1
    ):
        if int(number) != idx:
            raise ValueError(f"迁移清单缺少第 {idx} 项")
        if target == "删除":
            if idx in by_id:
                raise ValueError(f"代码块 {idx} 已标记删除，却还有实现")
        elif target == "-":
            if idx not in by_id:
                raise ValueError(f"代码块 {idx} 没有对应的实现")
            e = by_id.pop(idx)
            target = e.path.relative_to(ROOT).as_posix()
            if not section.startswith(CATEGORIES[e.category] + " / "):
                raise ValueError(f"代码块 {idx} 的目录与原分类不符")
        elif idx in by_id or not (ROOT / target).is_file():
            raise ValueError(f"第 {idx} 项迁移目标有误")
        items.append((idx, old, section, target, note, tests))
    if by_id or len(items) != sum(BLOCKS.values()):
        raise ValueError("迁移清单与原始 229 个代码块不一致")
    start = 0
    for cat, count in BLOCKS.items():
        for idx, _, section, *_ in items[start : start + count]:
            if not section.startswith(CATEGORIES[cat] + " / "):
                raise ValueError(f"第 {idx} 项的原分类有误")
        start += count
    return items


def demo(entry: Entry) -> str:
    """TSV 中的字面量反斜杠 n 用作代码换行。"""
    return "signed main()\n{\n  " + entry.usage.replace("\\n", "\n  ") + "\n}\n"
