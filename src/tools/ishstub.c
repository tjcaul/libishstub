#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef LIBISHSTUB_PATH
#define LIBISHSTUB_PATH "/usr/local/lib/libishstub.so"
#endif

#ifndef LIBISHSTUB_DBG_PATH
#define LIBISHSTUB_DBG_PATH "/usr/local/lib/libishstub.debug.so"
#endif

extern char **environ;

void usage(char *progname)
{
	printf("Usage: %s [-d] command [arg1 [arg2 ...]]\n", progname);
	puts("  Runs the given command with libishstub,");
	puts("  preventing `Bad system call' errors.");
	puts("");
	puts("  -d  Debug mode: print captured system calls");
}

int main(int argc, char **argv)
{
	int cmd_idx = 1; // index of command in argv
	char *libpath = LIBISHSTUB_PATH;

	if (argc < 2) {
		usage(argv[0]);
		return 1;
	}

	if (argv[1][0] == '-') {
		if (!strcmp(argv[1], "-d")) {
			if (argc >= 3) {
				libpath = LIBISHSTUB_DBG_PATH;
				cmd_idx += 1;
			} else {
				// -d followed by no command
				usage(argv[0]);
				return 1;
			}
		} else {
			// Option other than -d
			usage(argv[0]);
			return 1;
		}
	}


	if (access(libpath, R_OK | X_OK) != 0) {
		fprintf(stderr, "File not found: %s\n", LIBISHSTUB_PATH);
		return 1;
	}
	setenv("LD_PRELOAD", libpath, 1);
	execvpe(argv[cmd_idx], argv + cmd_idx, environ);
	perror("execvpe");
	return 127;
}
