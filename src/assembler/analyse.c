#include "assembler.h"

#include "string.h"

int analyze(s_token* tokens, s_all_lables* labels, uint16_t pc) {
	for (s_token* t = tokens; t != NULL; t = t->next) {
		switch (t->type) {
		case (TOKEN_INSTRUCTION): {
			pc++;
			break;
		}

		case (TOKEN_LABEL): {
			size_t len = strlen(t->value);

			if (len > 0 && t->value[len - 1] == ':') {
				t->value[len - 1] = '\0';

				int duplicate = 0;
				for (uint16_t i = 0; i < labels->cnt; i++) {
					if (strcmp(labels->labels[i].value, t->value) == 0) {
						duplicate = 1;
						break;
					}
				}

				if (duplicate) {
					fprintf(stderr, "duplicate label found, ignoring: %s\n", t->value);
					break;
				}

				if (labels->cnt >= MAX_LABELS) {
					fprintf(stderr, "too many labels: %s\n", t->value);
					return -1;
				}

				s_label new_label = {.j = pc, .value = t->value};
				labels->labels[labels->cnt++] = new_label;
			}

			break;
		}

		default:
			continue;
		}
	}

	return 0;
}
