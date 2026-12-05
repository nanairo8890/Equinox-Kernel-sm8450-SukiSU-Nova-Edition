#!/usr/bin/env bash
# Equinox Kernel by LF52406 - SukiSU Nova edition by Nanairo (local, not published).
#
# Builds the kernel Image with SukiSU Nova v3.0.0 (the KernelSU/ directory, built in), the
# in-tree SUSFS v2.4.0 wired to it, NoMount, BBR by default and Equinox's DroidSpaces KMI-safe profile.
# KernelSU-Next's production flow (build-production.sh) is not used by this edition.
#
#   CLANG_DIR=/path/to/clang/bin scripts/equinox/build-sukisu-nova.sh [out dir]
#
# Any recent Clang works; release builds use AOSP clang-r584948. LTO=full selects
# full LTO like official Equinox (needs well over 10 GB of RAM); ThinLTO is the default.
#
# The kernel trusts the official SukiSU Nova manager (com.sukisu.nova), whose certificate is the
# default of KernelSU/kernel/Kbuild (KSU_EXPECTED_SIZE and KSU_EXPECTED_HASH), so nothing is overridden.
set -euo pipefail

ROOT=$(cd "$(dirname "$0")/../.." && pwd)
OUT=$(realpath -m "${1:-$ROOT/out}")
[ -n "${CLANG_DIR:-}" ] && export PATH="$CLANG_DIR:$PATH"
export KBUILD_BUILD_USER="${KBUILD_BUILD_USER:-Nanairo}" KBUILD_BUILD_HOST="${KBUILD_BUILD_HOST:-Equinox}"
# OpenSSL 3 on the host has no ENGINE API (extract-cert); same flags as the GKI scripts
export HOSTCFLAGS="-DOPENSSL_IS_BORINGSSL -DOPENSSL_NO_ENGINE"
MAKE=(make -C "$ROOT" O="$OUT" ARCH=arm64 LLVM=1 LLVM_IAS=1 LOCALVERSION= PYTHON=python3)

for cmd in clang ld.lld make python3 cpio git; do
    command -v "$cmd" >/dev/null || { echo "[!] missing tool: $cmd"; exit 1; }
done

[ -f "$ROOT/KernelSU/kernel/Kbuild" ] || { echo '[!] KernelSU/kernel is missing'; exit 1; }
[ "$(readlink "$ROOT/drivers/kernelsu")" = ../KernelSU/kernel ] || { echo '[!] drivers/kernelsu link missing'; exit 1; }
# The in-tree SUSFS (fs/susfs.c, include/linux/susfs.h) is driven by KernelSU/kernel (selinux.c SID helpers,
# setuid_hook.c marks and the reboot task_work in supercall.c)
grep -q 'susfs_set_batch_sid' "$ROOT/KernelSU/kernel/selinux/selinux.c" || { echo '[!] SUSFS is not wired into KernelSU/kernel'; exit 1; }

rm -rf "$OUT"
mkdir -p "$OUT"
"${MAKE[@]}" -s gki_defconfig
(cd "$ROOT" && scripts/kconfig/merge_config.sh -m -O "$OUT" "$OUT/.config" \
    arch/arm64/configs/vendor/waipio_GKI.config \
    arch/arm64/configs/vendor/xiaomi_GKI.config \
    arch/arm64/configs/vendor/mondrian_GKI.config \
    arch/arm64/configs/vendor/debugfs.config \
    scripts/equinox/configs/gatito-sukisu-nova.config \
    scripts/equinox/configs/droidspaces-kmi-safe.config)
if [ "${LTO:-thin}" != full ]; then
    "$ROOT/scripts/config" --file "$OUT/.config" --disable LTO_CLANG_FULL --enable LTO_CLANG_THIN
fi
"${MAKE[@]}" -s olddefconfig

for opt in KSU KSU_SUSFS KALLSYMS_ALL KPROBES EXT4_FS NOMOUNT SYSVIPC CFI_CLANG MODVERSIONS DEFAULT_BBR; do
    grep -q "^CONFIG_$opt=y" "$OUT/.config" || { echo "[!] CONFIG_$opt is not enabled"; exit 1; }
done

rm -f "$OUT/include/config/auto.conf" "$OUT/include/config/auto.conf.cmd"
"${MAKE[@]}" -s olddefconfig
"${MAKE[@]}" -s prepare
"${MAKE[@]}" -s headers
release=$("${MAKE[@]}" -s kernelrelease)
[ "$release" = 5.10.269-Nanairo-SukiSU-Nova ] || { echo "[!] unexpected kernel release: $release"; exit 1; }

"${MAKE[@]}" -j"$(nproc)" Image
echo "[+] $OUT/arch/arm64/boot/Image ($release)"
echo "    Package it with scripts/equinox/package-anykernel.sh; with KMI_BASELINE set to a clean"
echo "    Equinox vmlinux.symvers it also requires 0 changed CRCs and 0 removed exports."
