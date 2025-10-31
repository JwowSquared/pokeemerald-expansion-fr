#!/usr/bin/env python3
import re
import os
from pathlib import Path
root = Path(__file__).resolve().parents[1]
old_list_path = root / 'tools' / 'old_defines_list.txt'

old_names = []
with open(old_list_path, 'r', encoding='utf-8') as f:
    for line in f:
        m = re.match(r"#define\s+(TRAINER_[A-Z0-9_]+)\s+(\d+)", line)
        if m:
            old_names.append(m.group(1))

skip_exts = {'.gba', '.sav', '.png', '.jpg', '.jpeg', '.gif', '.bmp', '.o', '.a', '.so', '.dll', '.exe'}
skip_dirs = {'build', '.git'}

old_pattern = re.compile(r"\b(" + "|".join(re.escape(n) for n in old_names) + r")\b")

results = {}
files_with_hits = set()
for dirpath, dirnames, filenames in os.walk(root):
    parts = Path(dirpath).parts
    if any(p in skip_dirs for p in parts):
        continue
    for fn in filenames:
        fp = Path(dirpath) / fn
        if fp.suffix.lower() in skip_exts:
            continue
        try:
            text = fp.read_text(encoding='utf-8')
        except Exception:
            try:
                text = fp.read_text(encoding='latin-1')
            except Exception:
                continue
        for m in old_pattern.findall(text):
            results.setdefault(m, 0)
            results[m] += 1
            files_with_hits.add(fp.relative_to(root))

log_path = root / 'tools' / 'old_defines_scan.log'
with open(log_path, 'w', encoding='utf-8') as out:
    if results:
        out.write('Remaining old identifiers found:\n')
        for name, count in sorted(results.items()):
            out.write(f'{name}: {count}\n')
        out.write('\nFiles containing hits:\n')
        for p in sorted(files_with_hits):
            out.write(str(p) + '\n')
    else:
        out.write('No remaining old identifiers found.\n')

print(f'Wrote scan log to {log_path}')
