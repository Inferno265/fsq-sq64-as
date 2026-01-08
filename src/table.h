#ifndef TABLE_H
#define TABLE_H

// 64-bit registers
#define RAX 0xB8
#define RCX 0xB9
#define RDX 0xBA
#define RBX 0xBB
#define RSP 0xBC
#define RBP 0xBD
#define RSI 0xBE
#define RDI 0xBF

// Extended registers (R8-R15) use same base opcode + REX.B
#define R8  0xB8
#define R9  0xB9
#define R10 0xBA
#define R11 0xBB
#define R12 0xBC
#define R13 0xBD
#define R14 0xBE
#define R15 0xBF

// REX prefixes
#define REXW 0x48   // 64-bit operand
#define REXB 0x49   // 64-bit operand + extended register (R8-R15)

// OPCODES
#define RET 0xC3
#define GLOBL 0xC4

// MOV opcode base (add B8 + register)
#define MOV 0xB8

// ADD/SUB opcodes (register to register)
#define ADD 0x01    // use ModR/M byte to specify registers
#define SUB 0x29    // use ModR/M byte

// JMP/CALL opcodes (relative 32-bit)
#define JMP 0xE9
#define CALL 0xE8

#endif // TABLE_H
