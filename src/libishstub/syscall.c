#include <sys/syscall.h>
#include <dlfcn.h>
#include <errno.h>
#include "debug.h"

long (*orig)(long, ...);

// Get the real syscall function so we can call it
// on non-stubbed syscalls
__attribute__((constructor))
void get_orig_syscall(void)
{
	orig = dlsym(RTLD_NEXT, "syscall");
	if (!orig)
		printf("dlsym(\"syscall\") failed\n");
}

long syscall(long number, long a, long b, long c, long d, long e, long f)
{
	if (number == SYS_seccomp) {
		printf("seccomp(%u, %u, %p) = -1\n", (unsigned int)a, (unsigned int)b, (void *)c);
		errno = ENOSYS;
		return -1;
	} else if (number == SYS_io_uring_setup) {
		printf("io_uring_setup(%u, %p) = -1\n", (unsigned int)a, (void *)b);
		errno = ENOSYS;
		return -1;
	} else if (number == SYS_futex_time64) {
		printf("futex_time64(%p, %d, %u, %p, %p, %u) = -1\n", (unsigned int *)a, (int)b, (unsigned int)c, (void *)d, (unsigned int *)e, (unsigned int)f);
		errno = ENOSYS;
		return -1;
	} else if (number == SYS_futex) {
		printf("futex(%p, %d, %u, %p, %p, %u) = -1\n", (unsigned int *)a, (int)b, (unsigned int)c, (void *)d, (unsigned int *)e, (unsigned int)f);
		errno = ENOSYS;
		return -1;
	} else if (number == SYS_setfsuid32) {
		printf("setfsuid32(%u) = -1\n", (unsigned int)a);
		errno = ENOSYS;
		return -1;
	} else {
		printf("syscall(%ld, ...)\n", number);
		/* For a syscall with e.g. 3 arguments, d, e, and f will be garbage,
		 * but the syscall will ignore them anyways.
		 */
		return orig(number, a, b, c, d, e, f);
	}
}
