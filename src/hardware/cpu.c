#include "cpu.h"
#include "settings.h"
#include "util.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int init_cpu(s_cpu* cpu) {
	if (!CPTR(cpu)) {
		return 0;
	}

	cpu->pc = 0;

	cpu->reg = calloc(0, REGISTER_COUNT * sizeof(*cpu->reg));
	if (!CPTR(cpu->reg)) {
		return 0;
	}

	return 1;
}

void free_cpu(s_cpu* cpu) {
	if (!CPTR(cpu)) {
		return;
	}

	cpu->pc = 0;
	SAFE_FREE(cpu->reg);
}
