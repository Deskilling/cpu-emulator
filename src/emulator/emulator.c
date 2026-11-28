#include "emulator.h"
#include "settings.h"
#include "cpu.h"
#include "mem.h"
#include "util.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// this probbalby should not exit but its easier that way
void init_emulator(s_emulator* emu) {
	if (!CPTR(emu)) {
		exit(-1);
	}

	emu->cpu = malloc(sizeof(*emu->cpu));
	if (!emu->cpu || !init_cpu(emu->cpu)) {
		SAFE_FREE(emu->cpu);
		exit(-1);
	}

	emu->mem = malloc(sizeof(*emu->mem));
	if (!emu->mem || !init_mem(emu->mem)) {
		free_cpu(emu->cpu);
		SAFE_FREE(emu->cpu);
		SAFE_FREE(emu->mem);
		exit(-1);
	}
}

void free_emulator(s_emulator* emu) {
	if (!CPTR(emu)) {
		return;
	}

	free_cpu(emu->cpu);
	SAFE_FREE(emu->cpu);

	free_mem(emu->mem);
	SAFE_FREE(emu->mem);
}

void exec_emulator(s_emulator* emu, uint32_t instr) {
	if (!emu) {
		fprintf(stderr, "invalid emulator pointer\n");
		exit(-1);
	}

	e_opcode opcode = (instr >> 16) & 0xFF;
	uint8_t rn = (instr >> 8) & 0xF;
	uint16_t rm = instr & 0xFFF;
	uint8_t rm_addr = rm & 0xFF;

	switch (opcode) {
	case MOV_RN_ADDR:
		emu->cpu->reg[rn] = emu->mem->data[rm_addr];
		break;
	case MOV_ADDR_RN:
		emu->mem->data[rm_addr] = emu->cpu->reg[rn];
		break;
	case MOV_RN_READ_RM:
		emu->cpu->reg[rn] = emu->mem->data[emu->cpu->reg[rm_addr % REGISTER_COUNT]];
		break;
	case MOV_READ_RN_RM:
		emu->mem->data[emu->cpu->reg[rn] % 256] = emu->cpu->reg[rm_addr % REGISTER_COUNT];
		break;
	case MOV_RN_LITERAL:
		emu->cpu->reg[rn] = rm_addr;
		break;
	case MOV_RN_RM:
		emu->cpu->reg[rn] = emu->cpu->reg[rm_addr % REGISTER_COUNT];
		break;
	case ADD:
		emu->cpu->reg[rn] += emu->cpu->reg[rm_addr % REGISTER_COUNT];
		break;
	case SUB:
		emu->cpu->reg[rn] -= emu->cpu->reg[rm_addr % REGISTER_COUNT];
		break;
	case MUL:
		emu->cpu->reg[rn] *= emu->cpu->reg[rm_addr % REGISTER_COUNT];
		break;
	case DIV:
		if (emu->cpu->reg[rm_addr % REGISTER_COUNT] != 0) {
			emu->cpu->reg[rn] /= emu->cpu->reg[rm_addr % REGISTER_COUNT];
		}
		break;
	case AND:
		emu->cpu->reg[rn] &= emu->cpu->reg[rm_addr % REGISTER_COUNT];
		break;
	case OR:
		emu->cpu->reg[rn] |= emu->cpu->reg[rm_addr % REGISTER_COUNT];
		break;
	case JZ:
		if (emu->cpu->reg[rn] == 0) {
			emu->cpu->pc += (int8_t)rm_addr;
		}
		break;
	case CMP:
		emu->cpu->reg[rn] = (emu->cpu->reg[rn] == emu->cpu->reg[rm_addr % REGISTER_COUNT]);
		break;
	case LESS:
		emu->cpu->reg[rn] = (emu->cpu->reg[rn] < emu->cpu->reg[rm_addr % REGISTER_COUNT]);
		break;
	case NOP:
		break;
	case ADDI:
		emu->cpu->reg[rn] += rm_addr;
		break;
	case SUBI:
		emu->cpu->reg[rn] -= rm_addr;
		break;
	case MULI:
		emu->cpu->reg[rn] *= rm_addr;
		break;
	case DIVI:
		if (rm_addr != 0) {
			emu->cpu->reg[rn] /= rm_addr;
		}
		break;
	case ANDI:
		emu->cpu->reg[rn] &= rm_addr;
		break;
	case ORI:
		emu->cpu->reg[rn] |= rm_addr;
		break;
	case CMPI:
		emu->cpu->reg[rn] = (emu->cpu->reg[rn] == rm_addr);
		break;
	case LESSI:
		emu->cpu->reg[rn] = (emu->cpu->reg[rn] < rm_addr);
		break;
	default:
		fprintf(stderr, "opcode %u not found\n", opcode);
		exit(-1);
	}

	emu->cpu->pc++;
}

void run_emulator(s_emulator* emu) {
	while (emu->cpu->pc < emu->instrCnt) {
#ifdef DEBUG
		printf("pc=%u instr=%x\n", emu->cpu->pc, emu->mem->program[emu->cpu->pc]);
#endif
		exec_emulator(emu, emu->mem->program[emu->cpu->pc]);
	}
}
