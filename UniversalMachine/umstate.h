/**************************************************************
 *
 *                              umstate.h
 *
 *     Assignment: UM
 *     Authors:  Bryan Cho, Jackie Coughlin
 *     Date:     4/10/2025
 *      
 *     Interfaces: Uses the interfaces of stdio, stdlib, assert, sequence, 
 *                 and bitpack.
 *
 *     Summary: Defines the interface for umstate.c, which implements the 
 *              core functionality for managing the state of the Universal 
 *              Machine (UM). 
 *
 *
 *              All functionalities of a standard Universal Machine are 
 *              declared within this file. There are 14 instructions 
 *              implemented in this file: conditional move, segmented load, 
 *              segmented store, addition, multiplication, division, bitwise, 
 *              NAND, halt, map segment, unmap segment, output, input, 
 *              load program, and load value
 *     
 *
 **************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <seq.h>
#include "bitpack.h"

/* ********** Um_opcode **********
 * Description: Enum representing the opcodes for UM instructions 
 * Fields: 
 *      CMOV (0): Conditional Move 
 *      SLOAD (1): Segmented Load 
 *      SSTORE (2): Segmented Store 
 *      ADD (3): Addition
 *      MUL (4): Multiplication
 *      DIV (5): Division
 *      NAND (6): Bitwise NAND
 *      HALT (7): Halt 
 *      MAP (8): Map Segment 
 *      UNMAP (9): Unmap Segment 
 *      OUT (10): Output
 *      IN (11): Input 
 *      LOADP (12): Load Program
 *      LV (13): Load Value 
*/ 
typedef enum Um_opcode {
        CMOV = 0, SLOAD, SSTORE, ADD, MUL, DIV,
        NAND, HALT, MAP, UNMAP, OUT, IN, LOADP, LV
} Um_opcode;

/* ********** UMstate **********
 * Description: Struct representing the state of the UM, including an array 
 * of 8 registers (32 bit words), a sequence of memory segments, a sequence 
 * of instructions, a sequence of unmapped ids, and a program counter 
 * Fields: 
 *      uint32_t registers[8]: 
 *              - an array of 8 registers each capable of holding a 32 bit word
 *      Seq_T memory_segments: 
 *              - a sequence of memory segments, where each segment itself is a
 *              sequence of 32 bit words 
 *      Seq_T instructions: 
 *              - a sequence that stores the instructions of memory_segment[0]
 *              - used to execute program 
 *      Seq_T unmapped_ids: 
 *              - a sequence of reusable segments IDs 
 *              - stores IDs of memory segments that have been unmapped and can
 *              be reused 
 *      uint32_t program_counter: 
 *              - 32-bit program counter that points to current instruction in 
 *              segment 0
 * Notes: 
 *      - initialized using "initialize_um" function
*/ 
typedef struct UMstate {
        /* 8 general purpose registers each holding one 32-bit word each */
        uint32_t registers[8]; 

        /* Sequence of memory segments (dynamic) */
        /* this stores a sequence of sequences */
        Seq_T memory_segments; 

        /* Sequence that stores the instructions/data of segment zero */
        Seq_T instructions;

        /* Sequence of reusable unmapped segment IDs */
        Seq_T unmapped_ids; 

        /* 32 bit program counter */
        uint32_t program_counter; 

} *UMstate;

UMstate initialize_um();
void execute_instruction(UMstate um, uint32_t instruction); 
void um_free(UMstate um);

void conditional_move(UMstate um, uint32_t reg_A, uint32_t reg_B, 
        uint32_t reg_C);
void map_segment(UMstate um, uint32_t reg_B, uint32_t reg_C);
void segmented_load(UMstate um, uint32_t reg_A, uint32_t reg_B, 
                                                        uint32_t reg_C);
void segmented_store(UMstate um, uint32_t reg_A, uint32_t reg_B, 
                                                        uint32_t reg_C);
void load_program(UMstate um, uint32_t reg_B, uint32_t reg_C);
void unmap_segment(UMstate um, uint32_t reg_C);
void output(UMstate um, uint32_t reg_C);
void input(UMstate um, uint32_t reg_C);
void load_values(UMstate um, uint32_t instruction);
void load_program(UMstate um, uint32_t reg_B, uint32_t reg_C);

