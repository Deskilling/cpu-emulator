#ifndef PARSERS_H
#define PARSERS_H

#include "emulator.h"

#include <stdio.h>

#define MAX_LABELS 256

typedef enum {
	TOKEN_INSTRUCTION = 0,
	TOKEN_REGISTER = 1,
	TOKEN_MEMORY = 2,
	TOKEN_LITERAL = 3,
	TOKEN_LABEL = 4,
	TOKEN_MEMORY_REGISTER = 5,
	TOKEN_EOF = 6,
} e_TokenType;

typedef struct {
	e_TokenType type;
	char* value;

	void* next;
} s_token;

typedef struct {
	const char* name;
	char* opcode;
	void (*builder)(char*, s_token*, s_token*, char*);
	e_TokenType dest_type;
	e_TokenType src_type;
} s_InstructionPattern;

typedef struct {
	char* value;
	uint16_t j;
} s_label;

typedef struct {
	s_label* labels;
	uint16_t cnt;
} s_all_lables;

void print_tokens(s_token* head);
const char* token_type_to_string(e_TokenType type);

s_token* lexer(FILE* file);
void free_tokens(s_token* head);

void assemble(s_token* tokens, s_emulator* emu);
int analyze(s_token* tokens, s_all_lables* labels, uint16_t pc);

#endif
