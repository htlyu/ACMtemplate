"""从手册目录、实际导出和最小调用生成单页离线索引。"""
import argparse
import json
from pathlib import Path

from catalog import CATEGORIES, ROOT, catalog, demo
from docs import explanations, fields, number
from paste import environment, snippet, sync


def render():
    sync()
    entries = catalog()
    notes = explanations(entries)
    rows = []
    for _, no, entry, code in number(entries):
        source = snippet([entry.name])
        assert code == source + "\n" + demo(entry)
        rows.append(dict(no=no, category=CATEGORIES[entry.category], name=entry.name,
                         title=entry.title, source=source, main=demo(entry),
                         fields=list(fields(entry, notes))))
    data = json.dumps(dict(env=environment(), rows=rows), ensure_ascii=False, separators=(",", ":"))
    layout = Path(__file__).with_name("offline.html.in").read_text(encoding="utf-8")
    return layout.replace("@@DATA@@", data.replace("<", r"\u003c"))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    dest = ROOT / "ACMtemplate.html"
    document = render()
    if parser.parse_args().check:
        if not dest.is_file() or dest.read_text(encoding="utf-8") != document:
            raise SystemExit("离线索引需要更新，请运行 make offline")
    else:
        dest.write_text(document, encoding="utf-8")
    print(f"离线索引共 {len(catalog())} 份模板")
