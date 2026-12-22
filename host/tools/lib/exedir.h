/*
 * exedir - a file next to the running program (host tools): the directory of the executable (/proc/self/exe on
 * Linux, _NSGetExecutablePath on macOS, symbolic links resolved; else argv0) plus "/name". The host tools find
 * their passes this way (cc: cpp/cpp, ../cas/cas; ranlib: ../ar/ar). Returns a malloc'ed string, 0 when the
 * directory cannot be found.
 */
#ifndef EXEDIR_H
#define EXEDIR_H
char *exe_sibling(const char *argv0, const char *name);
/* $WEGA_ROOT followed by path (a malloc'ed string); path itself when WEGA_ROOT is not set or empty */
char *wega_root(const char *path);
/* a file the tool reads, named as on WEGA: an absolute name below $WEGA_ROOT when it is there, else the name itself (the
   Makefiles of src name /lib/libc.a and the like, which the host tools find in the tree of the build); not for a file that
   the tool writes */
const char *wega_path(const char *path);
#endif
