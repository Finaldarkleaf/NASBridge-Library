"""Compile actual menu methods against a small host UI adapter."""
from pathlib import Path
import subprocess, sys
root = Path(__file__).resolve().parents[1]
source = (root / 'app/screens/library.cpp').read_text(encoding='utf-8')
methods = []
for signature in ['    void open_packages(', '    std::vector<std::size_t> visible_package_rows(', '    void update_packages(', '    void draw_packages(']:
    start = source.index(signature)
    # Each method ends at the class's four-space closing brace.
    end = source.index('\n    }', start) + len('\n    }')
    methods.append(source[start:end])
output = Path(sys.argv[2]) if len(sys.argv) > 2 and sys.argv[1] == '--emit' else root / 'build/host/package_menu_implementation.inc'
output.parent.mkdir(parents=True, exist_ok=True)
output.write_bytes(('\n'.join(methods)+'\n').encode())
if len(sys.argv) > 1 and sys.argv[1] == '--emit':
    sys.exit(0)
binary = output.parent / 'test_package_menu'
subprocess.run(['clang++-18', '-std=c++17', '-Wall', '-Wextra', '-Werror', '-I'+str(output.parent), str(root/'tests/test_package_menu.cpp'), '-o', str(binary)], check=True)
subprocess.run([str(binary)], check=True)
