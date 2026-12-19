#include <errno.h>
#include "debug.h"

int memfd_create(const char *name, unsigned int flags)
{
	if (name) {
		printf("memfd_create(%s, %u) = -1\n", name, flags);
	} else {
		// Don't dereference if pointer is NULL
		printf("memfd_create(%p, %u) = -1\n", name, flags);
	}
	errno = ENOSYS;
	return -1;
}
