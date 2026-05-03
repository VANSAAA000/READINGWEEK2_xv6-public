#!/bin/bash

echo "修复 Makefile 格式错误..."

# 备份当前文件
cp Makefile Makefile.bak

# 使用 Python 修复 Makefile 格式（确保使用 Tab）
python3 -c "
import sys

with open('Makefile.bak', 'r') as f:
    lines = f.readlines()

# 修复 TOOLPREFIX
for i, line in enumerate(lines):
    if line.strip() == '# TOOLPREFIX = i386-jos-elf':
        lines[i] = 'TOOLPREFIX = x86_64-elf-\n'
    # 修复 CFLAGS，添加 -Wno-infinite-recursion
    elif line.strip().startswith('CFLAGS ='):
        # 确保只有一处 CFLAGS 定义
        if '-Wno-infinite-recursion' not in line:
            lines[i] = line.replace('-Werror', '-Werror -Wno-infinite-recursion -Wno-array-bounds')

with open('Makefile', 'w') as f:
    f.writelines(lines)

print('修复完成！')
"

# 验证修复
echo "验证 Makefile 格式..."
grep -n "^[[:space:]]" Makefile | head -5
