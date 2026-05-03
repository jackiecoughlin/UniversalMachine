/**************************************************************
*
*                      load.c
*
*     Assignment: UM
*     Authors:  Bryan Cho, Jackie Coughlin
*     Date:     4/10/2025
*     
*     Interfaces: uses the interface of load.h
*
*     Summary: Defines the declarations for the function inside load.h
*
*
*              The file relies on the 'umstate.h' interface and assumes the 
*              UMstate object and file being passed in is valid. 
*              
*     
*    
*
*************************************************************/

#include "load.h"

#define BYTE 8
#define FIRST_LSB 24
#define LAST_LSB 0
#define WORD_SIZE 32


/* ********** load_program_file **********
 * Description: Reads a file containing program instructions and loads them 
 *              into UM's memory in segment 0 as 32-bit words 
 * Parameters: 
 *      UMstate um: the UMstate object 
 *      FILE *file: pointer to file containing UM instructions stored in big
 *                  endian order 
 * Returns: none 
 * Expects: 
 *      - um should not be null 
 *      - file should not be null 
 * Notes: none 
*/ 
void load_program_file(UMstate um, FILE *file)
{
        /* Assert file not null */
        assert(file != NULL); 

        /* allocate memory for both instructions and memory segments */
        um->memory_segments = Seq_new(5); 
        um->instructions = Seq_new(256);
         
        /* Read in a file that contains ASCII characters that we will 
        represent as uint8_t */
        int read_word;

        int lsb_iterator = FIRST_LSB;
        uint32_t word = 0; 
        int i = 0;
        while ( (read_word = fgetc(file) ) != EOF ) {
                /* counter = 0 need to make a new word */
                if (lsb_iterator == FIRST_LSB) {
                        word = Bitpack_newu(word, BYTE, lsb_iterator, 
                                                        (uint8_t)read_word);
                } else {
                        /* read in big endian order */ 
                        /* AT LEAST AS OF NOW THAT WE KNOW */
                        word = Bitpack_newu(word, BYTE, lsb_iterator, 
                                                        (uint8_t)read_word);
                }

                /* A complete 32-bit word has been read */
                if (lsb_iterator == LAST_LSB) {
                        Seq_addhi(um->instructions, (void *)(uintptr_t)word);
                        lsb_iterator = WORD_SIZE;
                        word = 0; /* reset value*/
                }
                lsb_iterator -= BYTE;
                i++;
        }
 
        /* Add instructions into memory_segments[0]; this is the 0 
        segment */
        Seq_addhi(um->memory_segments, um->instructions);
}