/* Lockdep is a Linux debug facility. This no-op is suitable only for
 * diagnostic compilation; real locking must be provided by IOLock/OSSpinLock. */
#ifndef RTL8821CE_LINUX_LOCKDEP_H
#define RTL8821CE_LINUX_LOCKDEP_H
#define lockdep_assert_held(lock) do { (void)(lock); } while (0)
#endif
