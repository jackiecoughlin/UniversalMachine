/**************************************************************
 *
 *                              load.h
 *
 *     Assignment: UM
 *     Authors:  Bryan Cho, Jackie Coughlin
 *     Date:     4/10/2025
 *      
 *     Interfaces: Uses the interfaces of "umstate.h"
 *
 *     Summary: This file implements the functionality for loading a UM program
 *              into memory. This file simply reads a file containing the 
 *              program instructions and loads those instructions into UM's 
 *              memory in segement 0. The file being read in is a binary file 
 *              containing the instructions in big-endian order. The 
 *              implementation for load_program_file ensures proper 
 *              initialization of segment 0 and handles the conversion of bytes 
 *              to 32-bit words. 
 *              
 *              
 *
 *     
 *
****************************************************************************/

#include "umstate.h"

void load_program_file(UMstate um, FILE *file);