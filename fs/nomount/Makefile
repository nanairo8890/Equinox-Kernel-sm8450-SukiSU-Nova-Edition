# Makefile for NoMount
# NoMount v2.4.0 by maxsteeel (https://github.com/maxsteeel/nomount, commit 950d2ca),
# vendored in-tree, plus this edition's changes: processes that the root driver/SUSFS
# umounted modules for see the stock filesystem, and no /sys/module/nomount/version
# when built in.
# Upstream reads the commit count with git, which here would count this kernel tree
# instead; it is fixed to the upstream count so `nm version` reports the same version
# as the v2.4.0 (875) release.
# Upstream also passes -fno-stack-protector, which is for its prebuilt LKMs; built in,
# NoMount keeps the kernel's stack protector.

obj-$(CONFIG_NOMOUNT) += nomount.o
ccflags-y += -DNOMOUNT_COMMIT_COUNT=\"875\"
ccflags-y += -std=gnu11 -Wno-declaration-after-statement -O3

ifeq ($(shell grep -qE '\(\*[[:space:]]*__get\)' $(srctree)/include/linux/xattr.h 2>/dev/null && echo 1 || echo 0),1)
ccflags-y += -DNM_HAS_XATTR__GET
endif

# Older kernels may backport the four-argument statx/getattr API.
ifeq ($(shell grep -qE 'vfs_getattr_nosec([^;]*,){3}' $(srctree)/include/linux/fs.h 2>/dev/null && echo 1 || echo 0),1)
ccflags-y += -DNM_HAS_GETATTR_REQUEST_MASK
endif
