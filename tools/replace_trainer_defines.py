#!/usr/bin/env python3
import re
import os
from pathlib import Path

root = Path(__file__).resolve().parents[1]
old_list_path = root / 'tools' / 'old_defines_list.txt'
opponents_path = root / 'include' / 'constants' / 'opponents.h'

# Read old defines
old_map = {}  # name -> id (int)
with open(old_list_path, 'r', encoding='utf-8') as f:
    for line in f:
        m = re.match(r"#define\s+(TRAINER_[A-Z0-9_]+)\s+(\d+)", line)
        if m:
            name = m.group(1)
            idx = int(m.group(2))
            old_map[name] = idx

# Read opponents.h and build id->newname map
id_to_new = {}  # id -> name
name_to_id_new = {}
with open(opponents_path, 'r', encoding='utf-8') as f:
    for line in f:
        m = re.match(r"#define\s+(TRAINER_[A-Z0-9_]+)\s+(\d+)", line)
        if m:
            name = m.group(1)
            idx = int(m.group(2))
            id_to_new[idx] = name
            name_to_id_new[name] = idx

# Build mapping old_name -> new_name (only where ID matches and new name exists)
replacements = {}
for old_name, idx in old_map.items():
    new_name = id_to_new.get(idx)
    if new_name and new_name != old_name:
        replacements[old_name] = new_name

print(f"Found {len(replacements)} replacements to apply.")

# File types to skip
skip_exts = {'.gba', '.sav', '.png', '.jpg', '.jpeg', '.gif', '.bmp', '.o', '.a', '.so', '.dll', '.exe'}
skip_dirs = {'build', '.git', 'tools'}  # skip tools to avoid rewriting the script or the old_defines_list

changed_files = []
log_entries = []

# Prepare regex patterns
# We'll sort by length desc to avoid partial overlaps
sorted_repls = sorted(replacements.items(), key=lambda x: -len(x[0]))
patterns = [(re.compile(r"\b" + re.escape(k) + r"\b"), v) for k, v in sorted_repls]

for dirpath, dirnames, filenames in os.walk(root):
    # Skip directories
    parts = Path(dirpath).parts
    if any(p in skip_dirs for p in parts):
        continue
    for fn in filenames:
        fp = Path(dirpath) / fn
        if fp.suffix.lower() in skip_exts:
            continue
        # Explicitly skip the opponents.h file
        if fp.resolve() == opponents_path.resolve():
            continue
        # Skip the old_defines_list
        if fp.resolve() == old_list_path.resolve():
            continue
        # Read file as text, try utf-8 with fallback
        try:
            text = fp.read_text(encoding='utf-8')
        except Exception:
            try:
                text = fp.read_text(encoding='latin-1')
            except Exception:
                # Binary or unreadable
                continue
        orig_text = text
        total_repl = 0
        for pat, new_name in patterns:
            (text, n) = pat.subn(new_name, text)
            total_repl += n
        if total_repl > 0:
            try:
                fp.write_text(text, encoding='utf-8')
                changed_files.append((str(fp.relative_to(root)), total_repl))
                log_entries.append(f"UPDATED {fp.relative_to(root)}: {total_repl} replacements")
            except Exception as e:
                log_entries.append(f"FAILED {fp.relative_to(root)}: {e}")

print('\n----- Summary -----')
print(f'Total files changed: {len(changed_files)}')
if len(changed_files) > 0:
    for p, n in changed_files:
        print(f' - {p}: {n} replacements')

# Verification: search for remaining old names
remaining = {}
old_pattern = re.compile(r"\b(" + "|".join(re.escape(k) for k in old_map.keys()) + r")\b")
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
            remaining.setdefault(m, 0)
            remaining[m] += 1

log_path = root / 'tools' / 'replace_trainer_defines.log'
with open(log_path, 'w', encoding='utf-8') as out:
    out.write('Replace run log\n')
    out.write('=================\n\n')
    out.write('\n'.join(log_entries) + '\n\n')
    out.write('Summary:\n')
    out.write(f'Total files changed: {len(changed_files)}\n\n')
    if remaining:
        out.write('Remaining old identifiers found:\n')
        for name, count in sorted(remaining.items(), key=lambda x: x[0]):
            out.write(f'{name}: {count} occurrences\n')
    else:
        out.write('No remaining old identifiers found.\n')

print(f'Wrote replace log to {log_path}')
print('\nDone.')
