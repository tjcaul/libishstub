#include <errno.h>
#include "debug.h"

int signalfd(int fd, const void *mask, int flags)
{
	printf("signalfd(%d, %p, %d)\n", fd, mask, flags);
	errno = ENOSYS;
	return -1;
}
