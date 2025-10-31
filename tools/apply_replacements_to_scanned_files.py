#!/usr/bin/env python3
import re
from pathlib import Path
root = Path(__file__).resolve().parents[1]
old_list_path = root / 'tools' / 'old_defines_list.txt'
opponents_path = root / 'include' / 'constants' / 'opponents.h'
scan_log = root / 'tools' / 'old_defines_scan.log'

# Read old defines
old_map = {}
with open(old_list_path, 'r', encoding='utf-8') as f:
    for line in f:
        m = re.match(r"#define\s+(TRAINER_[A-Z0-9_]+)\s+(\d+)", line)
        if m:
            old_map[m.group(1)] = int(m.group(2))

# Read opponents.h for new names
id_to_new = {}
with open(opponents_path, 'r', encoding='utf-8') as f:
    for line in f:
        m = re.match(r"#define\s+(TRAINER_[A-Z0-9_]+)\s+(\d+)", line)
        if m:
            id_to_new[int(m.group(2))] = m.group(1)

# Build mapping old->new
replacements = {}
for old, idx in old_map.items():
    new = id_to_new.get(idx)
    if new and new != old:
        replacements[old] = new

# Read scanned files from scan log
files = []
if scan_log.exists():
    with open(scan_log, 'r', encoding='utf-8') as f:
        text = f.read()
    # Files section starts at 'Files containing hits:'
    if 'Files containing hits:' in text:
        files_part = text.split('Files containing hits:')[-1]
        for line in files_part.splitlines():
            line = line.strip()
            if line:
                files.append(root / line)
else:
    print('No scan log found; aborting')
    raise SystemExit(1)

log_path = root / 'tools' / 'apply_replacements.log'
entries = []

# Prepare patterns
sorted_repls = sorted(replacements.items(), key=lambda x: -len(x[0]))
patterns = [(re.compile(r"\b" + re.escape(k) + r"\b"), v) for k, v in sorted_repls]

for fp in files:
    if not fp.exists():
        entries.append(f'MISSING {fp}')
        continue
    try:
        text = fp.read_text(encoding='utf-8')
    except Exception:
        try:
            text = fp.read_text(encoding='latin-1')
        except Exception:
            entries.append(f'UNREADABLE {fp}')
            continue
    orig = text
    total = 0
    for pat, new in patterns:
        (text, n) = pat.subn(new, text)
        total += n
    if total > 0:
        fp.write_text(text, encoding='utf-8')
        entries.append(f'UPDATED {fp.relative_to(root)}: {total} replacements')
    else:
        entries.append(f'NO_CHANGES {fp.relative_to(root)}')

with open(log_path, 'w', encoding='utf-8') as out:
    out.write('\n'.join(entries))

print(f'Wrote apply log to {log_path}')
