#include "assembler.h"
#include "util.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* pad_hex(const char* val) {
	static char buf[3] = {0};
	if (strlen(val) == 1) {
		buf[0] = '0';
		buf[1] = val[0];
		buf[2] = '\0';
		return buf;
	}
	return (char*)val;
}

void build_rr(char* hexStr, s_token* dest, s_token* src, char* opcode) {
	hexStr[0] = opcode[0];
	hexStr[1] = opcode[1];
	hexStr[2] = '0';
	hexStr[3] = dest->value[1];
	hexStr[4] = '0';
	hexStr[5] = src->value[1];
	hexStr[6] = '0';
	hexStr[7] = '0';
	hexStr[8] = '\0';
}

void build_rm(char* hexStr, s_token* dest, s_token* src, char* opcode) {
	hexStr[0] = opcode[0];
	hexStr[1] = opcode[1];
	hexStr[2] = '0';
	hexStr[3] = dest->value[1];
	char* padded = pad_hex(src->value);
	hexStr[4] = padded[0];
	hexStr[5] = padded[1];
	hexStr[6] = '0';
	hexStr[7] = '0';
	hexStr[8] = '\0';
}

void build_mr_reverse(char* hexStr, s_token* dest, s_token* src, char* opcode) {
	hexStr[0] = opcode[0];
	hexStr[1] = opcode[1];
	hexStr[2] = '0';
	hexStr[3] = src->value[1];
	char* padded = pad_hex(dest->value);
	hexStr[4] = padded[0];
	hexStr[5] = padded[1];
	hexStr[6] = '0';
	hexStr[7] = '0';
	hexStr[8] = '\0';
}

void build_mr(char* hexStr, s_token* dest, s_token* src, char* opcode) {
	hexStr[0] = opcode[0];
	hexStr[1] = opcode[1];
	char* padded = pad_hex(dest->value);
	hexStr[2] = padded[0];
	hexStr[3] = padded[1];
	hexStr[4] = '0';
	hexStr[5] = src->value[1];
	hexStr[6] = '0';
	hexStr[7] = '0';
	hexStr[8] = '\0';
}

void build_ri(char* hexStr, s_token* dest, s_token* src, char* opcode) {
	hexStr[0] = opcode[0];
	hexStr[1] = opcode[1];
	hexStr[2] = '0';
	hexStr[3] = dest->value[1];
	int value = atoi(src->value);
	uint8_t byte_val = (uint8_t)value;
	char hex[3];
	sprintf(hex, "%02X", byte_val);
	hexStr[4] = hex[0];
	hexStr[5] = hex[1];
	hexStr[6] = '0';
	hexStr[7] = '0';
	hexStr[8] = '\0';
}

void assemble(s_token* tokens, s_emulator* emu) {
	if (!CPTR(emu)) {
		return;
	}

	static const s_InstructionPattern patterns[] = {
	    {.name = "MOV", .opcode = "00", .builder = build_rm, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_MEMORY},
	    {.name = "MOV", .opcode = "01", .builder = build_mr_reverse, .dest_type = TOKEN_MEMORY, .src_type = TOKEN_REGISTER},
	    {.name = "MOV", .opcode = "02", .builder = build_mr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_MEMORY_REGISTER},
	    {.name = "MOV", .opcode = "03", .builder = build_mr, .dest_type = TOKEN_MEMORY_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "MOV", .opcode = "04", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},
	    {.name = "MOV", .opcode = "05", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},

	    {.name = "ADD", .opcode = "06", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "ADD", .opcode = "10", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "SUB", .opcode = "07", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "SUB", .opcode = "11", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "MUL", .opcode = "08", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "MUL", .opcode = "12", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "DIV", .opcode = "09", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "DIV", .opcode = "13", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "AND", .opcode = "0A", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "AND", .opcode = "14", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "OR", .opcode = "0B", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "OR", .opcode = "15", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "JZ", .opcode = "0C", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "CMP", .opcode = "0D", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "CMP", .opcode = "16", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "LESS", .opcode = "0E", .builder = build_rr, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_REGISTER},
	    {.name = "LESS", .opcode = "17", .builder = build_ri, .dest_type = TOKEN_REGISTER, .src_type = TOKEN_LITERAL},

	    {.name = "NOP", .opcode = "0F", .builder = NULL, .dest_type = 0, .src_type = 0},
	};

	s_label label_buf[MAX_LABELS];
	s_all_lables labels = {.labels = label_buf, .cnt = 0};

	if (analyze(tokens, &labels, emu->instrCnt) != 0) {
		return;
	}

	for (s_token* t = tokens; t != NULL; t = t->next) {
		switch (t->type) {
		case (TOKEN_INSTRUCTION): {
			s_token* dest = t->next;
			s_token* src = dest ? dest->next : NULL;

			if (!dest || !src) {
				fprintf(stderr, "Incomplete: %s\n", t->value);
				return;
			}

			if (src->type == TOKEN_LABEL) {
				int found = 0;
				for (uint16_t i = 0; i < labels.cnt; i++) {
					if (strcmp(labels.labels[i].value, src->value) == 0) {
						found = 1;
						int offset = (int)labels.labels[i].j - (int)(emu->instrCnt + 1);
						sprintf(src->value, "%d", offset);
						src->type = TOKEN_LITERAL;
						break;
					}
				}

				if (!found) {
					fprintf(stderr, "label not found %s\n", src->value);
					return;
				}
			}

			int matched = 0;
			for (int i = 0; patterns[i].name; i++) {
				if (strcmp(t->value, patterns[i].name) == 0 && dest->type == patterns[i].dest_type && src->type == patterns[i].src_type) {
					char hexStr[9] = {0};
					patterns[i].builder(hexStr, dest, src, patterns[i].opcode);
					emu->mem->program[emu->instrCnt++] = (uint32_t)strtoul(hexStr, NULL, 16) >> 8;
					matched = 1;
					break;
				}
			}

			if (!matched) {
				fprintf(stderr, "Invalid instruction: %s %s %s\n", t->value, dest->value, src->value);
				return;
			}

			break;
		}

		default:
			continue;
		}
	}
}
