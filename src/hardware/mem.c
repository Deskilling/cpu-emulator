#include "mem.h"
#include "settings.h"
#include "util.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int init_mem(s_mem* mem) {
	if (!CPTR(mem)) {
		return 0;
	}

	mem->data = NULL;
	mem->program = NULL;

	mem->data = calloc(MEM_DATA_SIZE, sizeof(*mem->data));
	if (!CPTR(mem->data)) {
		return 0;
	}

	mem->program = calloc(MEM_PROGRAMM_SIZE, sizeof(*mem->program));
	if (!CPTR(mem->program)) {
		SAFE_FREE(mem->data);
		return 0;
	}

	return 1;
}

void free_mem(s_mem* mem) {
	if (!CPTR(mem)) {
		return;
	}

	SAFE_FREE(mem->data);
	SAFE_FREE(mem->program);
}
