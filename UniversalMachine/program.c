/**************************************************************
*
*                      program.c
*
*     Assignment: UM
*     Authors:  Bryan Cho, Jackie Coughlin
*     Date:     4/10/2025
*     
*     Interfaces: uses the interface of load.h, and load.h uses the interface
*                 from umstate.h
*
*     Summary: This program implements the highest-level functionality for the 
*              UM. The program reads from a file or standard input, initializes
*              the UM state, and executes the instruction loop until the program
*              halts or no more instructions are left to be read. 
*              
*              The program roughly follows this format: 
*              
*              ./program [filename]
*               
*              If no filename is provided, the program reads from standard
*              input, in which the UM program must be in a valid binary format. 
*              The program initializes the UM state loads the program file into 
*              um's memory. 
*              
*     
*    
*
*************************************************************/

#include "load.h"

/* ********** main **********
 * Description: Main function for UM program. Opens input file or reads from 
 *              stdin, initializes um, loads program file, loops and executes 
 *              instructions. 
 * Parameters: 
 *      int argc: number of command line arguments 
 *      char* argv[]: array of command line arguments 
 * Returns: 0 if program executed correctly 
 * Expects: file or stdin contains valid UM program 
 * Notes: 
 *        um should not be NULL upon initialization
 *        file should be an existing file if provided
 */ 
int main (int argc, char *argv[]) {
        /* Open File if applicable, else read from stdin */
        FILE *file; 
        if (argc == 1) {
                file = stdin; 
        } else {
                file = fopen(argv[1], "r");
                if (file == NULL) {
                        fprintf(stderr, "file does not exist\n");
                        exit(EXIT_FAILURE);
                }
        } 
    
        /* Initialize UMstate */
        UMstate um = initialize_um(); 
        assert(um != NULL);

        /* Call load_program_file */
        load_program_file(um, file); 
        /* Close file fter loading the program */
        fclose(file); 

        /* Get instructions for execution loop */
        assert(Seq_length(um->memory_segments) != 0);                 

        /* Get segment 0 */
        um->instructions = Seq_get(um->memory_segments, 0);
        assert(um->instructions != NULL); 

        /* execution loop */
        for (um->program_counter = 0; 
        um->program_counter < 
        (uint32_t)(uintptr_t)Seq_length(Seq_get(um->memory_segments, 0)); 
                                                        um->program_counter++){
                uint32_t curr_instruction = 
                (uint32_t)(uintptr_t)Seq_get(um->instructions, 
                                                        um->program_counter);
        
                execute_instruction(um, curr_instruction);
 
        }

        /* Free UMstate */
        um_free(um);

        return 0;
}