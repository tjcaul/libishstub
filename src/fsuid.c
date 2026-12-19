#include <errno.h>
#include <sys/types.h>
#include "debug.h"

int setfsuid(uid_t fsuid)
{
	printf("setfsuid32(%d) = -1\n", fsuid);
	errno = ENOSYS;
	return -1;
}

int setfsgid(gid_t fsgid)
{
	printf("setfsgid32(%d) = -1\n", fsgid);
	errno = ENOSYS;
	return -1;
}
