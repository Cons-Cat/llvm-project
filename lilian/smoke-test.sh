#!/usr/bin/env bash
# Check a packaged toolchain inside manylinux_2_28, after BOLT and stripping,
# so a release is only published if it runs on GlibC 2.28.
#
#   lilian/smoke-test.sh <toolchain>
set -euo pipefail
trap 'echo "FAIL: line ${LINENO}: ${BASH_COMMAND}" >&2' ERR

toolchain=$1
bin=${toolchain}/bin
gcc_install_dir=$(dirname "$(gcc -print-libgcc-file-name)")
cd "$(mktemp -d)"

# Nothing may need a shared library that a distro might lack.
unexpected=$(find "${bin}" "${toolchain}/lib" -maxdepth 1 -type f -exec ldd {} \; 2>/dev/null |
  awk '/=>/ { print $1 }' | sort -u |
  grep -vE '^(linux-vdso|ld-linux-x86-64|lib(c|m|dl|pthread|rt|gcc_s|stdc\+\+|z|LLVM|clang-cpp|lldb))\.so' || true)
if [[ -n ${unexpected} ]]; then
  echo "FAIL: unexpected shared libraries:" ${unexpected}
  exit 1
fi

cat > hello.cpp <<'EOF'
extern "C" int printf(const char *, ...);
int main() {
  int x = 6 * 7;
  printf("hello-%d\n", x);
}
EOF
# Sections that compression would not shrink are left uncompressed, so give
# the debug info some bulk.
for i in $(seq 300); do
  echo "int function_${i}(int argument) { int local = argument * ${i}; return local; }"
done >> hello.cpp

# clang, lld, and zstd: link zstd-compressed debug info, then read it back.
"${bin}/clang++" --gcc-install-dir="${gcc_install_dir}" -g -gz=zstd -fuse-ld=lld hello.cpp -o hello
[[ $(./hello) == hello-42 ]]
"${bin}/llvm-readelf" -S hello | grep '\.debug_info' | grep C > /dev/null
"${bin}/llvm-dwarfdump" --debug-info hello | grep DW_TAG_subprogram > /dev/null

# clang-repl, in process and in `llvm-jitlink-executor`. Prompts go to stdout
# too, so look for a marker.
repl() {
  printf '%s\n' 'extern "C" int printf(const char *, ...);' 'printf("repl-%d\n", 6 * 7);' |
    "${bin}/clang-repl" "$@" | grep repl-42 > /dev/null
}
repl
repl --oop-executor

# lldb, through lldb-server. Containers may forbid turning off ASLR.
"${bin}/lldb" --batch -o 'settings set target.disable-aslr false' \
  -o 'breakpoint set -n main' -o run -o next -o 'frame variable x' hello |
  grep '(int) x = 42' > /dev/null

echo 'Smoke test passed.'
