#include <errno.h>
#include "debug.h"

long get_mempolicy(int *mode, unsigned long *nodemask, unsigned long maxnode, void *addr, unsigned long flags)
{
	if (mode && nodemask) {
		printf("get_mempolicy(*%p = %d, *%p = %lu, %p, %lu) = -1\n", mode, *mode, nodemask, *nodemask, addr, flags);
	} else {
		// Don't dereference if either pointer is NULL
		printf("get_mempolicy(%p, %p, %p, %lu) = -1\n", mode, nodemask, addr, flags);
	}
	// Weak attempt at simulating the output of a real get_mempolicy
	*mode = 0;
	*nodemask = 0;
	errno = ENOSYS;
	return -1;
}

long set_mempolicy(int mode, const unsigned long *nodemask, unsigned long maxnode)
{
	if (nodemask) {
		printf("set_mempolicy(%d, *%p = %lu, %lu) = -1\n", mode, nodemask, *nodemask, maxnode);
	} else {
		// Don't dereference if pointer is NULL
		printf("set_mempolicy(%d, %p, %lu) = -1\n", mode, nodemask, maxnode);
	}
	errno = ENOSYS;
	return -1;
}
