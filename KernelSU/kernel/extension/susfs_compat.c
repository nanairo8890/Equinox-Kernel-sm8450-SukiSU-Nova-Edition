// SPDX-License-Identifier: GPL-2.0
// Inert symbols referenced by the SUSFS selinux patches in security/selinux
// SukiSU Nova hides selinux state on its own (feature/selinux_hide.c), so the
// SUSFS-side selinux hide stays disabled
#include <linux/types.h>
#include <linux/mm_types.h>
#include <linux/jump_label.h>

#ifdef CONFIG_KSU_SUSFS
bool ksu_selinux_hide_running __read_mostly = false;
bool ksu_selinux_hide_enabled __read_mostly = false;
struct page *fake_status = NULL;
DEFINE_STATIC_KEY_FALSE(fake_status_initialize_key);

void initialize_fake_status(void)
{
}
#endif
