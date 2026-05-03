/**************************************************************
*
*                      umstate.c
*
*     Assignment: UM
*     Authors:  Bryan Cho, Jackie Coughlin
*     Date:     4/10/2025
*     
*     Interfaces: uses the interface of umstate.h
*
*     Summary: This file implements the core functionality for managing the 
*              Universal Machine um. This file includes the intialization of 
*              um, executing instructions, and eventually freeing allocated
*              memory. 
*
*              There are 14 instructions implemented in this file: conditional
*              move, segmented load, segmented store, addition, multiplication,
*              division, bitwise, NAND, halt, map segment, unmap segment, 
*              output, input, loadprogram, and load value. This file relies
*              on the "umstate.h" interface 
*              
*     
*    
*
*************************************************************/

#include "umstate.h"
#define BYTE 8
#define MAX_BYTE 255
#define MIN_BYTE 0

#define REG_LENGTH 3
#define OPCODE_LENGTH 4

#define OPCODE_INDEX 28
#define REG_A_INDEX 6
#define REG_B_INDEX 3
#define REG_C_INDEX 0

#define REG_A_VALUE_LSB 25
#define REG_A_VALUE_WIDTH 3
#define VALUE_LSB 0
#define VALUE_WIDTH 25



/* ********** initialize_um **********
 * Description: Allocates and initializes a UMstate object and its associated
 *              components
 * Parameters: None 
 * Returns: An initialized UMstate um object 
 * Expects: um should not be NULL
 * Notes: memory_segments sequence initialized in load.c   
*/
UMstate initialize_um()
{
        UMstate um = malloc(sizeof(struct UMstate)); 
        assert(um != NULL); 

        /* Initalize empty sequence for unmapped_ids */
        um->unmapped_ids = Seq_new(256); 
        /* 256 is a baseline value (that's a hint), so in reality, this value
        is not very important in terms of functionality */

        /* Initialize program counter to be zero */
        um->program_counter = 0;

        /* All registers are 0 */
        for (unsigned i = 0; i < 8; i++) {
                um->registers[i] = 0; 
        }

        /* Program counter points to $m[0][0], ie first word in 0 segment */
        return um;

} 


/* ********** execute_instruction **********
 * Description: Decodes and executes a single instruction for UM
 * Parameters: 
 *        um: a UMstate object a 
 *        instruction: 32 bit word containing the instruction 
 * to be executed 
 * Returns: none
 * Expects: um not NULL, instruction should be a valid 32-bit word 
 * Notes: none 
*/ 
void execute_instruction(UMstate um, uint32_t instruction) {
        /* Decode the instruction */
        uint32_t opcode = Bitpack_getu(instruction, OPCODE_LENGTH, 
                                                                OPCODE_INDEX);
       
        /* Extract bits 6-8 */
        uint32_t reg_A = Bitpack_getu(instruction, REG_LENGTH, REG_A_INDEX); 
        /* Extract bits 3-5 */
        uint32_t reg_B = Bitpack_getu(instruction, REG_LENGTH, REG_B_INDEX); 
        /* Extract bits 0-2 */
        uint32_t reg_C = Bitpack_getu(instruction, REG_LENGTH, REG_C_INDEX); 
        
        /* Execute instruction based on opcode */
        switch (opcode) {
                /* 0. Conditional Move */
                case CMOV: 
                        conditional_move(um, reg_A, reg_B, reg_C);
                        break; 
                
                /* 1. Segmented Load */
                case SLOAD: {
                      segmented_load(um, reg_A, reg_B, reg_C);
                      break; 
                }
                
                /* 2. Segmented Store */
                case SSTORE: {
                        segmented_store(um, reg_A, reg_B, reg_C); 
                        break; 
                }

                /* 3. Addition */
                case ADD: 
                        um->registers[reg_A] = (um->registers[reg_B] 
                                + um->registers[reg_C]);  
                        break; 
                
                /* 4. Multiplication */
                case MUL: 
                        um->registers[reg_A] = (um->registers[reg_B] 
                                * um->registers[reg_C]); 
                        break;
                
                /* 5. Division */
                case DIV:
                        um->registers[reg_A] = um->registers[reg_B] / 
                                                        um->registers[reg_C];
                        break; 
                        
                /* 6. Bitwise NAND */
                case NAND: 
                        um->registers[reg_A] = ~(um->registers[reg_B] & 
                        um->registers[reg_C]);
                        break;
                
                /* 7. Halt */
                case HALT: 
                        um_free(um);
                        exit(0);
                        break;
                
                /* 8. Map Segment */
                case MAP: 
                        map_segment(um, reg_B, reg_C); 
                        break; 

                /* 9. Unmap Segment */
                case UNMAP:
                        unmap_segment(um, reg_C);
                        break; 

                /* 10. Output */
                case OUT:
                        output(um, reg_C);
                        break;

                /* 11. Input */
                case IN:
                        input(um, reg_C); 
                        break; 

                /* 12. Load Program */
                case LOADP:
                        load_program(um, reg_B, reg_C); 
                        break; 

                /* 13. Load Value */  
                case LV: 
                        load_values(um, instruction);
                        break;
        }

}


/* ********** conditional_move **********
 * Description: If value in register $r[C] does not equal 0, then updates the 
 * value in $r[B] with the value in $r[A]
 * Parameters: 
 *      UMstate um: UMstate object 
 *      uint32_t reg_A: index of destination register 
 *      uint32_t reg_B: index of source register 
 *      uint32_t reg_C: index of register whose value determine whether 
 *                      value is updated 
 * Returns: none 
 * Expects: 
 *      - um should not be NULL 
 *      - reg_A, reg_B, reg_C valid registers 
 * Notes: none 
*/ 
void conditional_move(UMstate um, uint32_t reg_A, uint32_t reg_B, 
                                                        uint32_t reg_C)
{
        if (um->registers[reg_C] != 0) {
                um->registers[reg_A] = um->registers[reg_B]; 
        }
}


/* ********** um_free **********
 * Description: Frees all memory associated with the UMstate object including
 *              the umstate object itself
 * Parameters: 
 *       um: the UMstate object
 * Returns: None 
 * Expects: um should not be NULL
 * Notes: none 
*/
void um_free(UMstate um)
{
        /* free the unmapped ids segment */
        if (um->unmapped_ids != NULL) {
                Seq_free(&um->unmapped_ids);
        }

        uint32_t memory_segment_length = Seq_length(um->memory_segments);

        /* free each memory segment */
        for (uint32_t i = 0; i < memory_segment_length; i++) {
                Seq_T segment = Seq_get(um->memory_segments, i);

                if (segment != NULL) {
                        Seq_free(&segment);
                }
        }

        /* free the general memory segment */
        Seq_free(&(um->memory_segments));

        free(um);

}


/* ********** segmented_load **********
 * Description: Loads a value from a memory segment into a register 
 * Parameters: 
 *      UMstate um: the UMstate object
 *      uint32_t reg_A: index of register where value will stored 
 *      uint32_t reg_B: index of register contining ID of the memory 
 *                      segment to access
 *      uint32_t reg_C: index of register containing the offset within 
 *                      the memory segment
 * Returns: none 
 * Expects: 
 *      - um should not be NULL
 *      - $r[B] should correspond with an existing segment
 * Notes: none
*/
void segmented_load(UMstate um, uint32_t reg_A, uint32_t reg_B, uint32_t reg_C)
{
        /* Retrieve memory segment with ID $r[B]*/
        Seq_T segment = Seq_get(um->memory_segments, um->registers[reg_B]);
        
        /* Assign value from memory to the register $r[A] */
        /* segment[um->registers[reg_C]] accesses word at 
        offset $r[C] within retrieved segment */

        um->registers[reg_A] = (uint32_t)(uintptr_t)Seq_get(segment, 
                                                        um->registers[reg_C]);
}


/* ********** segmented_store **********
 * Description: Stores a value from a register into a specific offset
 *              in a segment of the memory segment
 * Parameters: 
 *      UMstate um: the UMstate object
 *      uint32_t reg_A: index of register where value will stored 
 *      uint32_t reg_B: index of register contining ID of the memory 
 *                      segment to access
 *      uint32_t reg_C: index of register containing the offset within 
 * Returns: none 
 * Expects: 
 *      - um should not be NULL
 *      - $r[B] should correspond with an existing segment
*/ 
void segmented_store(UMstate um, uint32_t reg_A, uint32_t reg_B, 
                                                                uint32_t reg_C)
{

        /* Retrieve memory segment with ID $r[A] */
        Seq_T segment = Seq_get(um->memory_segments, um->registers[reg_A]);

        /* Replace value in the retrieved segment at index register $r[B] 
        with the value at register C */
        Seq_put(segment, um->registers[reg_B], 
                                (void *)(uintptr_t)um->registers[reg_C]);      
}


/* ********** load_values **********
 * Description: Decodes an instruction to extract a value and loads it into a 
 *              specific register 
 * Parameters: 
 *      UMstate um: the UMstate object 
 *      uint32_t instruction: a 32-bit word containing the instruction to 
 *                            decode 
 *      uint32_t reg_A: index of the register where the extracted value will 
 *                      be stored 
 * Returns: none 
 * Expects: 
 *      - um should not be NULL
 *      - the instruction is a valid 32 bit word 
 *      - reg_A is a valid register index 
 * Notes: none 
*/ 
void load_values(UMstate um, uint32_t instruction)
{
        /* Ensures only the 3 least significant bits (bits 27-25) are extracted
                                                                        */
        uint32_t reg_A = Bitpack_getu(instruction, REG_A_VALUE_WIDTH, 
                                                        REG_A_VALUE_LSB);
        /* assert reg_A */
        /* Extract the least significant 25 bits 
        (bits 24 - 0)*/
        uint32_t value = Bitpack_getu(instruction, VALUE_WIDTH, VALUE_LSB);
        /* set $r[A] to that value */
        um->registers[reg_A] = value; 
}


/* ********** output **********
 * Description: Outputs the value stored in the specified register to standard
 *              output
 * Parameters: 
 *      UMstate um: the UMstate object 
 *      uint32_t reg_C: the index of the register containing value to output 
 * Returns: none 
 * Expects: 
 *      - um should not be NULL 
 *      - value in $r[C] is between 0 and 255 (inclusive) 
 * Notes: none 
*/ 
void output(UMstate um, uint32_t reg_C)
{
        if (um->registers[reg_C] > 255) {
                printf("%u\n", um->registers[reg_C]);
                fprintf(stderr, 
                "Error: Out of Bounds\n"); 
                exit(EXIT_FAILURE); 
        }
        putchar(um->registers[reg_C]); 
}


/* ********** input **********
 * Description: Reads a value from standard input and loads it into the 
 *              specified register $r[C] 
 * Parameters: 
 *      - UMstate um: the UMstate object 
 *      - uint32_t reg_C: the index of the register where the input value will
 *                        be stored 
 * Returns: none 
 * Expects: 
 *      - the UMstate object um is not NULL
 *      - input should be less than the value 256 (trivially, should also be
          be a non-negative number)
 * Notes: none  
*/ 
void input(UMstate um, uint32_t reg_C)
{
        /* Gets input from I/O device */
        uint32_t input_byte = getchar(); 

        /* if end of input, $r[C] is loaded with a full 32-bit 
        word in which evey bit is 1 */
        if (input_byte == (uint32_t)EOF) {
                um->registers[reg_C] = 0xFFFFFFFF; 
        }

        /* $r[C] is loaded with input (must be a value from 0 to 255) */
        if (input_byte <= MAX_BYTE) {
                um->registers[reg_C] = (uint32_t)input_byte; 
        } else {
                /* error check */
                fprintf(stderr, "Error: Input not a value from 0 to 255"); 
                exit(EXIT_FAILURE); 
        }
}


/* ********** load_program **********
 * Description: Replaces $m[0] with a duplicate of $m[$r[B]] and sets the 
 *              program_counter to point to $m[$r[C]]; the original segment
 *              $m[0] is abandoned 
 * Parameters: 
 *      - UMstate um: the UMstate object 
 *      - uint32_t reg_B: the index of the register containing the segment ID
 *                        to load 
 *      - uint32_t reg_C: the index of the register containing the offset 
 *                        within the segment 
 * Returns: none 
 * Expects: 
 *      - um should not be NULL
 *      - the segment ID in $r[B] corresponds to an existing segment 
 * Notes: none 
*/
void load_program(UMstate um, uint32_t reg_B, uint32_t reg_C)
{
        /* Get segment ID and offset  */
        uint32_t segment_id = um->registers[reg_B]; 
        uint32_t offset = um->registers[reg_C]; 

        /* If not equal to 0, you replace it */
        if (segment_id != 0) {
                /* Duplicate $m[$r[B]] */
                Seq_T duplicate_segment = 
                                Seq_get(um->memory_segments, segment_id); 
                assert(duplicate_segment != NULL);
                
                /* Duplicate the segment */
                uint32_t original_length = Seq_length(duplicate_segment);
                Seq_T new_duplicated_segment = Seq_new(original_length);     
                
                for (uint32_t i = 0; i < original_length; i++) {
                        uint32_t curr_value = 
                        (uint32_t)(uintptr_t)Seq_get(duplicate_segment, i);
                        Seq_addhi(new_duplicated_segment, 
                                                (void *)(uintptr_t)curr_value);
                }
                

               Seq_put(um->memory_segments, 0, new_duplicated_segment);
               Seq_free(&(um->instructions));
               um->instructions = new_duplicated_segment;
        }

        /* Set program counter to $m[0][$r[C]] */
        Seq_T segment_0 = Seq_get(um->memory_segments, 0); 
        assert(segment_0 != NULL); 
        /* Ensure offset within bounds */
        assert(offset < (uint32_t)Seq_length(segment_0));
        /* Get segment_0 at offset of $r[C] */
        um->program_counter = offset - 1; 
}


/* ********** map_segment **********
 * Description: Creates a new memory segment of size $r[C] and maps it to a
 *              segment ID. If there are unmapped segment IDS available, one is
 *              reused, otherwise a new segment ID is created in sequence 
 *              memory_segment. 
 * Parameters: 
 *      UMstate um: the UMstate object 
 *      uint32_t reg_B: index of the register where the new segment ID will be
 * stored 
 *      uint32_t reg_C: index of register containing size of new segment 
 * Returns: none 
 * Expects: 
 *      - um should not be NULL 
 * Notes: none 
*/ 
void map_segment(UMstate um, uint32_t reg_B, uint32_t reg_C)
{
        /* Get size of $r[C] (number of words from $r[C]*/
        uint32_t segment_size = um->registers[reg_C]; 

        /* Create new_segment of segment_size */
        Seq_T new_segment = Seq_new(segment_size); 
        assert(new_segment != NULL);

        /* Initialize all the words in new_segment to 0 */
        uint32_t zero = 0;
        for (unsigned i = 0; i < segment_size; i++) {
                Seq_addhi(new_segment, (void *)(uintptr_t) zero); 
        }

        /* Determine segment ID to use */
        uint32_t segment_id; 
        /* Check if any unmapped segment IDs are available */
        if (Seq_length(um->unmapped_ids) > 0) {
                /* Reuse an unmapped segment ID */
                /* Remove and retrieve the lowest unmapped segment ID */
                segment_id = (uint32_t)(uintptr_t)Seq_remlo(um->unmapped_ids); 
                /* Map new segment to $m[$r[B]] */
                Seq_put(um->memory_segments, segment_id, new_segment);
        } else {
                /* Use next available segment ID */
                /* Add unrecognized ID to memory segments */
                segment_id = Seq_length(um->memory_segments); 

                /* Map new segment to $m[$r[B]] */
                /* Assume that if segment_id is not in unmapped_ids, then
                   program should just add the segment ot the sequence of
                   memory segments */
                Seq_addhi(um->memory_segments, new_segment); 
        }

        /* Store segment ID in $r[B] */
        um->registers[reg_B] = segment_id; 
}


/* ********** unmap_segment **********
 * Description: Unmaps a memory segment $m[$r[C]], frees the memory and makes 
 *              its segment ID available for reuse. 
 * Parameters: 
 *      UMstate um: the UMstate object 
 *      uint32_t reg_C: index of register containing segment ID to unmap
 * Returns: none 
 * Expects: 
 *      - um should not be NULL 
 * Notes: none 
*/ 
void unmap_segment(UMstate um, uint32_t reg_C)
{
        uint32_t segment_id = um->registers[reg_C]; 

        uint32_t memory_segment_length = 
                        (uint32_t)(intptr_t)Seq_length(um->memory_segments);
        
        assert(segment_id < memory_segment_length);

        /* Get the segment to be unmapped */
        Seq_T segment = Seq_get(um->memory_segments, segment_id);

        if (segment != NULL) {
                Seq_free(&segment);
        }

        /* Overwrite the segment with NULL to mark as unmapped */
        Seq_put(um->memory_segments, segment_id, NULL);                     

        /* Save the segment ID for future reuse */
        Seq_addhi(um->unmapped_ids, (void *)(uintptr_t)segment_id); 
}




