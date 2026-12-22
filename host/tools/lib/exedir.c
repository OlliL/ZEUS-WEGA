/* exedir - see exedir.h */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#include "exedir.h"

char *
exe_sibling(const char *argv0, const char *name)
{
	char exe[PATH_MAX], real[PATH_MAX], *slash, *path;
	ssize_t n = -1;

#ifdef __APPLE__
	uint32_t size = sizeof exe;
	if (_NSGetExecutablePath(exe, &size) == 0)
		n = strlen(exe);
#else
	n = readlink("/proc/self/exe", exe, sizeof exe - 1);
	if (n > 0)
		exe[n] = 0;
#endif
	if (n <= 0) {
		if (argv0 == 0 || strlen(argv0) >= sizeof exe)
			return 0;
		strcpy(exe, argv0);
	}
	if (realpath(exe, real))
		strcpy(exe, real);
	slash = strrchr(exe, '/');
	if (slash)
		*slash = 0;
	else
		strcpy(exe, ".");
	path = malloc(strlen(exe) + strlen(name) + 2);
	if (path)
		sprintf(path, "%s/%s", exe, name);
	return path;
}

char *
wega_root(const char *path)
{
	const char *r = getenv("WEGA_ROOT");
	char *s;

	if (r == 0 || *r == 0)
		r = "";
	s = malloc(strlen(r) + strlen(path) + 1);
	if (s == 0) {
		fprintf(stderr, "out of memory\n");
		exit(1);
	}
	return strcat(strcpy(s, r), path);
}

const char *
wega_path(const char *path)
{
	const char *r = getenv("WEGA_ROOT");
	char *s;

	if (r == 0 || *r == 0 || path[0] != '/')
		return path;
	s = wega_root(path);
	if (access(s, 0) == 0)
		return s;
	free(s);
	return path;
}
