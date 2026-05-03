/*
 * umlab.c
 *
 * Functions to generate UM unit tests. Once complete, this module
 * should be augmented and then linked against umlabwrite.c to produce
 * a unit test writing program.
 *  
 * A unit test is a stream of UM instructions, represented as a Hanson
 * Seq_T of 32-bit words adhering to the UM's instruction format.  
 * 
 * Any additional functions and unit tests written for the lab go
 * here. 
 *  
 */


#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <seq.h>
#include <bitpack.h>


typedef uint32_t Um_instruction;
typedef enum Um_opcode {
        CMOV = 0, SLOAD, SSTORE, ADD, MUL, DIV,
        NAND, HALT, ACTIVATE, INACTIVATE, OUT, IN, LOADP, LV
} Um_opcode;


/* Functions that return the two instruction types */

Um_instruction three_register(Um_opcode op, int ra, int rb, int rc) 
{
        /* Pack op into 32-bit using following info */ 
        /* Shift op to most significant 4 bits */  
        /* Shift register A (ra) to bits 6-8 */ 
        /* Shift register B (rb) to bits 3-5 */  
        /* Register C (sc) occupies bits 0-2 */
        return (op << 28) | (ra << 6) | (rb << 3) | rc; 
}



/* Wrapper functions for each of the instructions */

typedef enum Um_register { r0 = 0, r1, r2, r3, r4, r5, r6, r7 } Um_register;

/* Case 0: Conditional */
static inline Um_instruction conditional(Um_register a, Um_register b, 
                                                                Um_register c)
{
        return three_register(CMOV, a, b, c); 
}

/* Case 1: Segmented Load */
static inline Um_instruction segmented_load(Um_register a, Um_register b, 
                                                                Um_register c)
{
        return three_register(SLOAD, a, b, c); 
}

/* Case 1: Segmented Store */
static inline Um_instruction segmented_store(Um_register a, Um_register b, 
                                                                Um_register c)
{
        return three_register(SSTORE, a, b, c); 
}

/* Case 3: Addition */
static inline Um_instruction add(Um_register a, Um_register b, Um_register c) 
{
        return three_register(ADD, a, b, c);
}

/* Case 4: Multiplication */
static inline Um_instruction multiplication(Um_register a, Um_register b, 
                                                                Um_register c)
{
        return three_register(MUL, a, b, c); 
}

/* Case 5: Division */
static inline Um_instruction division(Um_register a, Um_register b, 
                                                                Um_register c)
{
        return three_register(DIV, a, b, c); 
}

/* Case 6: NAND */
static inline Um_instruction nand(Um_register a, Um_register b, Um_register c)
{
        return three_register(NAND, a, b, c); 
}

/* Case 7: Halt */
static inline Um_instruction halt(void) 
{
        return three_register(HALT, 0, 0, 0);
}

/* Case 8: Map_segment */
static inline Um_instruction map_segment(Um_register b, Um_register c)
{
        return three_register(ACTIVATE, 0, b, c);
}
/* Case 9: Unmap_segment */
static inline Um_instruction unmap_segment(Um_register c)
{
        return three_register(INACTIVATE, 0, 0, c);
}

/* Case 10: Output */
Um_instruction output(Um_register c) 
{
        return three_register(OUT, 0, 0, c);
}

/* Case 11: Input */
Um_instruction input(Um_register c)
{
        return three_register(IN, 0, 0, c);
}

/* Case 12: Load Program */
Um_instruction load_program(Um_register b, Um_register c)
{
        return three_register(LOADP, 0, b, c);
}

/* Case 13: Load Value */
Um_instruction loadval(unsigned ra, unsigned val) 
{
        /* Shift LV to most significant 4 bits */
        /* LV/opcode bits 28-31 */ 
        /* Register A 25-27 bits */
        /* value bits 0-24 */ 
        return (LV << 28) | (ra << 25) | (val); 
}

/* Functions for working with streams */
static inline void append(Seq_T stream, Um_instruction inst)
{
        assert(sizeof(inst) <= sizeof(uintptr_t));
        Seq_addhi(stream, (void *)(uintptr_t)inst);
}

const uint32_t Um_word_width = 32;

void Um_write_sequence(FILE *output, Seq_T stream)
{
        assert(output != NULL && stream != NULL);
        int stream_length = Seq_length(stream);
        for (int i = 0; i < stream_length; i++) {
                Um_instruction inst = (uintptr_t)Seq_remlo(stream);
                for (int lsb = Um_word_width - 8; lsb >= 0; lsb -= 8) {
                        fputc(Bitpack_getu(inst, 8, lsb), output);
                }
        }   
}

void build_input_test(Seq_T stream)
{
        append(stream, input(r1)); 
        append(stream, output(r1));
        append(stream, halt());
}

/* Unit tests for the UM */

/* Case 0: Conditional Test */
/* Unit test for conditional move operation that verifies the conditional 
move correctly updtes a register when the condition is non-zero and does not 
update the register when the condition is 0 */
void build_simple_conditional_test(Seq_T stream)
{
        /* Check not equal to 0 */
        append(stream, loadval(r1, 'a')); 
        append(stream, loadval(r2, 'b')); 
        append(stream, loadval(r3, 1)); 
        /* Perform conditional move */
        append(stream, conditional(r2, r1, r3)); 
        /* r2 should now be updated to 'a' */
        append(stream, output(r2)); 

        /* Check not equal to 0 */
        append(stream, loadval(r4, 'a')); 
        append(stream, loadval(r5, 'b')); 
        append(stream, loadval(r6, 0)); 
        
        /* Perform conditional move */
        append(stream, conditional(r5, r4, r6)); 
        /* r5 should not be updated; should still be 'b' */
        append(stream, output(r5)); 
        
}

/* Case 1: Segmented Load */
/* Unit test for the segmented load operation in the UM that verifies a value 
cn be correctly loaded from a specific segment and offset in memory */
void build_segmented_simple_test(Seq_T stream)
{
        /* if segment 2 contains $m[2] = [42, 99, 123] */
        /* output should be 99 */

        /* Load values into registers */
        /* Load segment ID (2) into r1 */
        append(stream, loadval(r1, 2)); 
        /* Load offset (1) into r2 */
        append(stream, loadval(r2, 1)); 

        /* Perform segmented load */
        append(stream, segmented_load(r3, r1, r2)); 

        /* Output should be 99 */
        append(stream, output(r3)); 
        append(stream, halt()); 
}

/* Case 3: complex add test */
/* Unit test for the add operation in the UM verifying that the add operation
correctly computes the sum of two registers and stores the result in a 
destination register. Also responsible for testing the addition of multiple 
registers */
void build_add_test(Seq_T stream)
{
        append(stream, loadval(r2, 'a'));
        append(stream, loadval(r3, 4));
        /* 'a' + 4 should be e */
        append(stream, add(r1, r2, r3));
        append(stream, output(r1));

        /* Testing multiple registers */
        append(stream, loadval(r5, 'f'));
        append(stream, loadval(r3, 10));
        append(stream, add(r1, r5, r3));
        /* 'f' + 10 should be p */
        append(stream, output(r1));

        
        /* Addition with multiple registers */
        append(stream, halt());

}     

/* Case 3: Addition */
/* Unit test for the addition operation in the UM verifying that the add 
operation correctly computes the sum of two registers and stores the result 
in a destination register */
void build_simple_add(Seq_T stream)
{
        append(stream, loadval(r2, 20));
        append(stream, loadval(r3, 30));
        append(stream, add(r1, r2, r3));
        append(stream, output(r1));
        append(stream, halt());
} 

/* Case 4: Multiplication simple */
/* Unit test for the multiplication operation in the UM verifying that the 
multiplication operation correctly computes the product of two registers 
and stores the result in a destination register */
void build_simple_multiplication_test(Seq_T stream)
{
        /* ! x 2 = B */
        append(stream, loadval(r1, '!')); 
        append(stream, loadval(r2, 2)); 
        append(stream, multiplication(r3, r1, r2)); 
        append(stream, output(r3));

}

/* Case 4: Multiplication complex */
/* Unit test for the multiplication operation in the UM verifying that the 
operation correctly computes the product of two registers and stores the 
result in a destination register. It also tests consecutive multiplication 
instructions. */
void build_multiplication_test(Seq_T stream)
{
        /* 11 * 4 = 44 = ',' */
        append(stream, loadval(r1, 11)); 
        append(stream, loadval(r2, 4)); 
        append(stream, multiplication(r3, r1, r2)); 

        /* ',' * 2 = 88 = 'X' */
        append(stream, loadval(r4, 2)); 
        append(stream, multiplication(r5, r3, r4)); 
        append(stream, output(r5)); 
        
        append(stream, halt());
}

/* Case 5: Division Simple */
/* Unit test for the division operation in the UM verifying that the operation
correctly computes the quotient of two registers and stores the result in a
destination register */
void build_simple_division_test(Seq_T stream)
{
        /* 'd' / 2 = '2' */
        append(stream, loadval(r1, 'd'));
        append(stream, loadval(r2, 2));
        append(stream, division(r3, r1, r2));
        append(stream, output(r3));

        append(stream, halt());
}

/* Case 5: Division (more complex) */
/* Unit test for the division operation in the UM verifying that the 
operation correctly computes the quotient of two registers and stores the 
result in a destination register. It also tests consecutive division 
operations */
void build_division_test(Seq_T stream)
{
        /* 120 / 2 = 60 */
        append(stream, loadval(r1, 120));
        append(stream, loadval(r2, 2));
        append(stream, division(r3, r1, r2));

        /* 60 / 2 = 30 */
        append(stream, loadval(r4, 2));
        append(stream, division(r1, r3, r4));

        /* 30 + 6 = 36 = '$' */
        append(stream, loadval(r5, 6));
        append(stream, add(r3, r1, r5));
        append(stream, output(r3));

        append(stream, halt());
}

/* Case 6: Bitwise NAND */
/* Unit test for the NAND operation in the UM verifying that the NAND
operation correctly computes the bitwise NAND of two registers and stores 
the result in a destination register */
void build_nand_simple_test(Seq_T stream)
{
        /* binary rep for 'a': 01100001 (decimal 97) */
        append(stream, loadval(r1, 'a')); 
        append(stream, loadval(r2, 'a')); 
        append(stream, nand(r3, r1, r2)); 
        append(stream, nand(r2, r3, r3));

        /* should output 'a' */
        append(stream, output(r2)); 

        append(stream, halt()); 
}

/* Case 6: Bitwise NAND 2 */
/* Unit test for the NAND operation in the UM verifying the NAND opertion 
correctly computes the bitwise NAND of two registers with different values 
and stores the result in a destination register */
void build_nand_simple_test2(Seq_T stream)
{
        append(stream, loadval(r1, 193)); 
        append(stream, loadval(r2, 194)); 
        append(stream, nand(r1, r2, r1)); 

        append(stream, loadval(r3, 300));

        append(stream, add(r5, r1, r3));

        append(stream, output(r5));

        append(stream, halt()); 
}

/* Case 7: Halt */
/* Unit test for the halt in the UM verifying that the halt operation 
correctly terminates the program execution */
void build_halt_test(Seq_T stream)
{
        append(stream, halt());
}

/* Case 13: Load Value */
/* Constructs a unit test for the load value operation in the UM verifying 
that the load value operation correctly loads values into registers and 
outputs them */
void build_load_test(Seq_T stream)
{
        append(stream, loadval(r2, 'A'));
        append(stream, loadval(r3, '9'));
        append(stream, output(r2));
        append(stream, output(r3));
        append(stream, halt());
}

/* Case 13: Load Value (more complex) */
/* Constructs a unit test for the halt and load value instructions 
verifying that the halt operation immediately terminates program execution 
even if additional instructions (loadval) are added after the halt 
instruction is called */
void build_verbose_halt_test(Seq_T stream)
{
        append(stream, halt());
        append(stream, loadval(r1, 'B'));
        append(stream, output(r1));
        append(stream, loadval(r1, 'a'));
        append(stream, output(r1));
        append(stream, loadval(r1, 'd'));
        append(stream, output(r1));
        append(stream, loadval(r1, '!'));
        append(stream, output(r1));
        append(stream, loadval(r1, '\n'));
        append(stream, output(r1));
}

/* Case 13: loadval, Case 3: Addition, Case 5: Division */
/* Constructs a unit test for the addition and division operations in the UM 
verifying that the ddition operation correctly computes the sum of two 
registers and that the division operation correctly computes the quotient 
of two registers such that the registers being passed to division had been
previously operated on by addition */
void build_basic_add(Seq_T stream)
{
        append(stream, loadval(r1, 133));
        append(stream, loadval(r2, 7));
        append(stream, add(r3, r1, r2));
        append(stream, loadval(r5, 2));
        append(stream, division(r2, r3, r5));
        append(stream, output(r2));
        append(stream, halt());
}

/* Case 11: Input */
/* Unit test for the input operation in the UM verifying the input operation
correctly reads a character from standard input and stores it in a register. 
It also ensures the stored value can be correctly output */
void build_full_input_test(Seq_T stream)
{
        /* '9' */
        append(stream, input(r0)); 
        /* '@' */
        append(stream, input(r1)); 

        append(stream, add(r2, r0, r1));
        /* should output 'y' */
        append(stream, output(r2));

        append(stream, halt());
}

/* Case 13: loadval, Case 3: addition */
/* Constructs a unit test for the addition and loadval operations in the UM
verifying the addition operation correctly computes the sum of two registers 
and stores the result in a destination register. It also ensures that the 
result is correctly output as a character */
void build_digit_test(Seq_T stream)
{
        /* Load the value 48 into register r1 */ 
        append(stream, loadval(r1, 48));
        /* Load 6 into r2 */ 
        append(stream, loadval(r2, 6));
        /* Add r1 and r2, placing the resulting value into r3 */ 
        append(stream, add(r3, r1, r2));
        /* Output the result (r3) which should print the digit */ 
        append(stream, output(r3));
        /* As always, halt */ 
        append(stream, halt()); 
}

/* Case 8: Map Segment and Case 2: Segmented Store */
/* Tests both for map segment and segmented store */
void build_map_segment_test(Seq_T stream)
{
        /* Map segment  */
        /* b */
        append(stream, loadval(r0, 3)); 
        /* segment size */ 
        append(stream, loadval(r1, 5)); 
        /* offset */
        append(stream, loadval(r2, 4));  

        /* map segment 3 of size 5 */
        append(stream, map_segment(r0, r1));

        /* initialize segment with known values */ 
        append(stream, loadval(r4, 'N')); 
        /* store 42 at offset 4 in segment 3 */
        append(stream, segmented_store(r0, r2, r4)); 
        /* load value at offset 4 from segment 3  */
        append(stream, segmented_load(r3, r0, r2));
        append(stream, output(r3)); 

        append(stream, halt());
}

/* Case 12: Load Program */
/* loads a program from a different segment
   if program infinite loops or segfaults, then the functionality does not work
   as intended */
void build_load_program_test(Seq_T stream)
{
        /* Map segment  */
        /* b */
        append(stream, loadval(r0, 1)); 
        /* segment size */ 
        append(stream, loadval(r1, 5));
        /* offset */
        append(stream, loadval(r2, 9));

        append(stream, loadval(r3, 0));
        append(stream, segmented_load(r4, r3, r2));

        /* map segment 1 of size 5 */
        append(stream, map_segment(r0, r1));

        append(stream, loadval(r6, 0));

        append(stream, segmented_store(r0, r6, r4));

        /* r3 is junk for us */
        append(stream, load_program(r0, r3));
        append(stream, halt());
}

/* Case 12: Load Program */
/* loads a program into segment zero from segment zero; basically, segment
zero should not change, however the program counter should change (skipping
over )*/
void build_load_program_zero(Seq_T stream)
{
        append(stream, loadval(r0, 0)); 
        append(stream, loadval(r1, 5)); 
        append(stream, loadval(r2, 7)); 

        append(stream, loadval(r5, 'a'));
        append(stream, load_program(r0, r2));

        append(stream, loadval(r7, 'b'));
        append(stream, output(r7));
        append(stream, output(r5));
        append(stream, halt());
}