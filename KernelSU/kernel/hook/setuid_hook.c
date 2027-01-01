#include <linux/compiler.h>
#include <linux/version.h>
#include <linux/slab.h>
#include <linux/task_work.h>
#include <linux/thread_info.h>
#include <linux/seccomp.h>
#include <linux/printk.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/string.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/uidgid.h>

#include "policy/allowlist.h"
#include "hook/setuid_hook.h"
#include "klog.h" // IWYU pragma: keep
#include "manager/manager_identity.h"
#include "infra/seccomp_cache.h"
#include "supercall/supercall.h"
#include "hook/tp_marker.h"
#include "feature/kernel_umount.h"
#include "feature/mount_hide.h"

#ifdef CONFIG_KSU_SUSFS
#include <linux/workqueue.h>
#include <linux/susfs.h>
#include <linux/susfs_def.h>
#include "selinux/selinux.h"

extern struct work_struct susfs_extra_works;

/*
 * Marks the process the way SUSFS expects, based on how the upstream susfs4ksu patch does it
 * for zygote and zygote_next children. Returns:
 *   bit 0: SUSFS asks for its extra works after the umount
 *   bit 1: the kernel umount must be skipped (zygote_next lives in the init namespace)
 */
#define SUSFS_SETUID_EXTRA_WORK BIT(0)
#define SUSFS_SETUID_SKIP_UMOUNT BIT(1)

static unsigned int ksu_susfs_setresuid_marks(uid_t old_uid, uid_t new_uid)
{
    bool next;

    // This runs after the syscall, so current already has the new uid
    if (old_uid != 0)
        return 0;

    if (susfs_is_sid_equal(current_cred(), susfs_zygote_sid))
        next = false;
    else if (susfs_is_sid_equal(current_cred(), susfs_zygote_next_sid))
        next = true;
    else
        return 0;

    // The manager is handled before, and it is never umounted
    if (is_uid_manager(new_uid))
        return 0;

    if (is_isolated_process(new_uid) || (is_appuid(new_uid) && ksu_uid_should_umount(new_uid))) {
        susfs_set_current_proc_no_su();
        susfs_set_current_proc_umounted();
        if (next)
            susfs_set_current_proc_umounted_for_zygote_next();
        return SUSFS_SETUID_EXTRA_WORK | (next ? SUSFS_SETUID_SKIP_UMOUNT : 0);
    }

    // Root allowed apps keep everything; the rest only lose su
    if (!ksu_is_allow_uid_for_current(new_uid))
        susfs_set_current_proc_no_su();

    return next ? SUSFS_SETUID_SKIP_UMOUNT : 0;
}
#endif /* CONFIG_KSU_SUSFS */

int ksu_handle_setresuid(uid_t old_uid, uid_t new_uid)
{
    // we rely on the fact that zygote always call setresuid(3) with same uids

    if (unlikely(is_uid_manager(new_uid))) {
        spin_lock_irq(&current->sighand->siglock);
        ksu_seccomp_allow_cache(current->seccomp.filter, __NR_reboot);
        ksu_set_task_tracepoint_flag(current);
        spin_unlock_irq(&current->sighand->siglock);

        ksu_install_fd();
        return 0;
    }

    if (ksu_is_allow_uid_for_current(new_uid)) {
        if (current->seccomp.mode == SECCOMP_MODE_FILTER && current->seccomp.filter) {
            spin_lock_irq(&current->sighand->siglock);
            ksu_seccomp_allow_cache(current->seccomp.filter, __NR_reboot);
            spin_unlock_irq(&current->sighand->siglock);
        }
        ksu_set_task_tracepoint_flag(current);
    } else {
        ksu_clear_task_tracepoint_flag_if_needed(current);
    }

#ifdef CONFIG_KSU_SUSFS
    {
        unsigned int marks = ksu_susfs_setresuid_marks(old_uid, new_uid);

        // Handle kernel umount
        if (!(marks & SUSFS_SETUID_SKIP_UMOUNT))
            ksu_handle_umount(old_uid, new_uid);

        // Defer the extra susfs works so this path is not blocked
        if ((marks & SUSFS_SETUID_EXTRA_WORK) && !work_pending(&susfs_extra_works))
            schedule_work(&susfs_extra_works);
    }
#else
    // Handle kernel umount
    ksu_handle_umount(old_uid, new_uid);
#endif

    return 0;
}

void __init ksu_setuid_hook_init(void)
{
    ksu_kernel_umount_init();
    ksu_mount_hide_init();
}

void __exit ksu_setuid_hook_exit(void)
{
    pr_info("ksu_core_exit\n");
    ksu_kernel_umount_exit();
    ksu_mount_hide_exit();
}
