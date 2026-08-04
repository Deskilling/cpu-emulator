#ifndef UTIL_H
#define UTIL_H

#include <stdio.h>
#include <stdlib.h>

#define CPTR(ptr) (check_pointer(ptr, __FILE__, __LINE__, 1))
#define SAFE_FREE(ptr) save_free((void**)&(ptr), __FILE__, __LINE__)

static inline int check_pointer(void* ptr, const char* file, int line, int print) {
	if (!ptr) {
		if (print) {
			fprintf(stderr, "WARNING: Pointer check failed in %s:%d\n", file, line);
		}
		return 0;
	}
	return 1;
}

static inline void save_free(void** ptr, const char* file, int line) {
	if (check_pointer(*ptr, file, line, 0)) {
		free(*ptr);
		*ptr = NULL;
	} else {
		fprintf(stderr, "WARNING: Attempted to free NULL pointer in %s:%d\n", file, line);
	}
}

#endif
