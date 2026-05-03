#include "load.h"

// /* Struct for UM */
// typedef struct UMstate {
//         /* 8 general purpose registers each holding one 32-bit word each */
//         uint32_t registers[8]; 

//         /* Sequence of memory segments (dynamic) */
//         uint32_t **memory_segments; 
//         // Seq_T memory_segments; 
//         // maybe use sequence instead??

//         /* Sequence of reusable unmapped segment IDs */
//         Seq_T unmapped_ids; 

//         /* Number of allocated memory segments */ 
//         uint32_t memory_size; 
//         /* Max number of allocated memory segments before resizing */
//         /* We will update this whenever it reaches max capacity */
//         uint32_t max_size; 

//         /* 32 bit program counter */
//         uint32_t program_counter; 

//         // /* Pointer to 0 segment */
//         // uint32_t *segment_zero; 

// } *UMstate;

void initialize_test(UMstate um);
void load_file_test(UMstate um);
void load_halt_test(UMstate um);
void multiple_words(UMstate um);
void load_add_test(UMstate um);
void add_functionality_test(UMstate um);
void load_functionality_test(UMstate um);
void memory_segment_test(UMstate um);
void memory_segment_test2(UMstate um);
void segmented_store_test(UMstate um); 
void test_map_segment(UMstate um);
void map_test_example(UMstate um);
void load_program_test(UMstate um); 



int main(int argc, char *argv[])
{
        // (void) argc;
        /************* INITIALIZATION TEST ***********************/
//     initialize_test(um);
    /****************************************************************** */

    /******************* LOADING FILE TEST ***************************** */
        // load_program_file(um, );
//     load_file_test(um);
        // load_halt_test(um);

        // multiple_words(um);
        // load_add_test(um);
        /************************************************************** */
        /* Open File if applicable, else read from stdin */
        FILE *file; 
        if (argc == 1) {
                file = stdin; 
        } else {
                file = fopen(argv[1], "r");
                assert(file != NULL);                               
        } 

        // /* Initialize UMstate */
        UMstate um = initialize_um(); 
        (void) um;

        // /* Call load_program_file */
        load_program_file(um, file); 

        // /* Close file after loading the program */
        fclose(file); 

        /* TEST IF LOAD PROGRAM FILE FUNCTION WORKED CORRECTLY */
        



/******************* UNIT TESTINGS FOR FUNCTIONS IN C CODE *******************/

        /* NOTE 1 */
        /* These functions are commented out because they aren't able to 
        all work together; each test had to be separately created, or else
        it leads to unexpected behavior */

        /* NOTE 2 */
        /* These functions are used to primarily test functions that are used
        in memory (e.g. neglecting instructions that do simple arithmetic) 
        because we wanted to have more control over these functionalities so 
        we could create more thorough test cases */

/*************************** TESTING BEGINS HERE *****************************/
        
        // segmented_store_test(um);

        // map_test_example(um);

        // memory_segment_test(um);
        // memory_segment_test2(um);

        // load_program_test(um); 


        // /* Get instructions for execution loop */
        // assert(Seq_length(um->memory_segments) != 0);                

        // /* Get segment 0 */
        // Seq_T instructions = Seq_get(um->memory_segments, 0);
        // assert(instructions != NULL); 


/*************************** TESTING ENDS HERE *******************************/

        /* Free UMstate */
        um_free(um);

        return 0;
}


/* Case 12: load program */
/* Test for the load program ooperation in the UM verifying a segment can be 
created, populated with values, and added to the memory segments of UM. Also 
checks the length of memory segments is properly updated after adding new 
segment */
void load_program_test(UMstate um)
{

        /* Create a segment to load */
        Seq_T segment = Seq_new(3); 
        (void) um; 
        Seq_addhi(segment, (void *)(uintptr_t)10); 
        Seq_addhi(segment, (void *)(uintptr_t)20); 
        Seq_addhi(segment, (void *)(uintptr_t)30); 

        /* print length of memory segments*/
        printf("length: %u\n", Seq_length(um->memory_segments));

        /* Add segment to memory_segments at index 1 */
        Seq_addhi(um->memory_segments, segment);
        //---------------------------------------

        Seq_T segment2 = Seq_new(4); 
        (void) um; 
        Seq_addhi(segment2, (void *)(uintptr_t)5); 
        Seq_addhi(segment2, (void *)(uintptr_t)15); 
        Seq_addhi(segment2, (void *)(uintptr_t)25); 
        Seq_addhi(segment2, (void *)(uintptr_t)35);

        Seq_addhi(um->memory_segments, segment2);


        um->registers[1] = 1;
        um->registers[2] = 2;

        load_program(um, 1, 2); 
        Seq_T segment_zero = Seq_get(um->memory_segments, 0);
        assert(Seq_length(segment_zero) == 3);
        assert(um->program_counter == 30);

        // load_program(um, 1, )
}

/* Case 8: Map Segment */
/* Test for the map segment operation in the UM verifying a new segment is 
correctly created, intialized, and added to the memory_segments sequence. 
Also checks segment is correctly stored in specified register */
void map_test_example(UMstate um)
{
        um->registers[0] = 1; // a
        um->registers[1] = 1; // b
        um->registers[2] = 5; // c

        um->registers[3] = 7;

        map_segment(um, 1, 2);


        // Seq_T segment = Seq_get(um->memory_segments, 1); 
        // printf("segment: %u\n", (uint32_t)(uintptr_t)segment);

        /* Verify segment ID in $r[B] */
        uint32_t segment_id = um->registers[1];
        assert(segment_id == 1);

        /* Get new segment */
        Seq_T new_segment = Seq_get(um->memory_segments, segment_id); 
        assert(new_segment != NULL);
        // printf("segment id: %u\n", segment_id);

        uint32_t new_seg_length = Seq_length(new_segment);
        assert(new_seg_length == 5);
        // printf("new_segment: %u\n", new_seg_length);

// -----------------------------------------------------------------------

        um->registers[6] = 2; // b
        um->registers[7] = 8; // c

        map_segment(um, 6, 7);
        assert(Seq_length(um->memory_segments) == 3);
        // since we mapped, another segment, the length should have incremented

        
        Seq_T new_segment2 = Seq_get(um->memory_segments, 2);
        assert(Seq_length(new_segment2) == 8);
        // the length of the added sequence should be 8 since the value at 
        // our register 'c' is 8
// ---------------------------------------------------------------------------

        um->registers[2] = 1; // c
        unmap_segment(um, 1);
        // the unmapped ids should have incremented by 1
        assert(Seq_length(um->unmapped_ids) == 1);

        // value should be 1 (unmapped ids at index 0) since we unmapped from 
        // 1
        uint32_t value = (uint32_t)(uintptr_t)Seq_get(um->unmapped_ids, 0);
        assert(value == 1);

        // the length of memory segments should remain unchanged
        assert(Seq_length(um->memory_segments) == 3);

//----------------------------------------------------------------------------
        um->registers[4] = 10; // b 
        um->registers[5] = 12; // c
        map_segment(um, 3, 5);

        // we map it to , so memory segments length should NOT be incremented
        assert(Seq_length(um->memory_segments) == 3);

        // length of the added memory segment should be 12
        Seq_T new_segment3 = Seq_get(um->memory_segments, 1);
        assert(Seq_length(new_segment3) == 12);
        assert(Seq_length(um->unmapped_ids) == 0);

//---------------------------------------------------------------------------

        um->registers[5] = 1; // c
        unmap_segment(um, 5);

        // memory segments length should NOT be incremented
        assert(Seq_length(um->memory_segments) == 3);
        // unampped ids should have one more element
        assert(Seq_length(um->unmapped_ids) == 1);

// -------------------------------------------------------------------

        um->registers[4] = 2; // b
        um->registers[5] = 5; // c
        map_segment(um, 4, 5);

        // we map it to , so memory segments length should NOT be incremented
        assert(Seq_length(um->memory_segments) == 3);

        Seq_T new_segment4 = Seq_get(um->memory_segments, 1);
        assert(Seq_length(new_segment4) == 5);
        assert(Seq_length(um->unmapped_ids) == 0);

//--------------------------------------------------------------------------

        um->registers[5] = 2; // c
        unmap_segment(um, 5);


        map_segment(um, 4, 5);
        assert(Seq_length(um->memory_segments) == 3);
        
        Seq_T new_segment5 = Seq_get(um->memory_segments, 2);
        printf("length: %u\n", Seq_length(new_segment5));
        assert(Seq_length(new_segment5) == 2);

        um->registers[6] = 2;
        map_segment(um, 4, 6);
        assert(Seq_length(um->memory_segments) == 4);
}


/* Case 1: Segmented Load */
/* Test for memory segment operations in the UM and verifies segments can 
be created, populated with values, and ensures the registers are updated 
to proper location specified */
void memory_segment_test(UMstate um)
{
        Seq_T segment_1 = Seq_new(5);
        
        uint32_t word1 = 234324; 
        uint32_t word2 = 2342;
        uint32_t word3 = 32434;
        uint32_t word4 = 6435;

        Seq_addhi(segment_1, (void *)(uintptr_t)word1); 
        Seq_addhi(segment_1, (void *)(uintptr_t)word2);
        Seq_addhi(segment_1, (void *)(uintptr_t)word3); 
        Seq_addhi(segment_1, (void *)(uintptr_t)word4);

        Seq_addhi(um->memory_segments, segment_1);

        um->registers[1] = 1;
        um->registers[2] = 3;

        segmented_load(um, 0, 1, 2);

        assert(um->registers[0] == 6435);
}

/* Case 1: Segmented Load */
/* Test for memory segment operations in the UM and verifies segments can 
be created, populated with values, and ensures the registers are updated 
to proper location specified */
void memory_segment_test2(UMstate um)
{
        Seq_T segment_1 = Seq_new(5);
        
        uint32_t word1 = 234324; 
        uint32_t word2 = 2342;
        uint32_t word3 = 32434;
        uint32_t word4 = 6435;

        Seq_addhi(segment_1, (void *)(uintptr_t)word1); 
        Seq_addhi(segment_1, (void *)(uintptr_t)word2);
        Seq_addhi(segment_1, (void *)(uintptr_t)word3); 
        Seq_addhi(segment_1, (void *)(uintptr_t)word4);

        Seq_addhi(um->memory_segments, segment_1);

        um->registers[1] = 1;
        um->registers[2] = 2;

        segmented_load(um, 0, 1, 2);

        assert(um->registers[0] == 32434);
}

/* Case 2: Segmented Store */
/* Constructs a test for the segmented store operation in the UM verifying 
that a value from a register is correctly stored in a specific segment at a
specified offset in memory */
void segmented_store_test(UMstate um)
{
        Seq_T segment_1 = Seq_new(5);
        
        uint32_t word1 = 234324; 
        uint32_t word2 = 2342;
        uint32_t word3 = 32434;
        uint32_t word4 = 6435;

        Seq_addhi(segment_1, (void *)(uintptr_t)word1); 
        Seq_addhi(segment_1, (void *)(uintptr_t)word2);
        Seq_addhi(segment_1, (void *)(uintptr_t)word3); 
        Seq_addhi(segment_1, (void *)(uintptr_t)word4);

        Seq_addhi(um->memory_segments, segment_1);

        um->registers[0] = 1;
        um->registers[1] = 1;
        um->registers[2] = 99;

        assert((uint32_t)(uintptr_t)Seq_get(segment_1, 1) == 2342);

        segmented_store(um, 0, 1, 2);


        uint32_t updated_value = (uint32_t)(uintptr_t)Seq_get(segment_1, 1); 
        
        assert(updated_value == 99); 

        Seq_T segment_2 = Seq_new(5);
        
        uint32_t word5 = 324; 
        uint32_t word6 = 4212;
        uint32_t word7 = 984;
        uint32_t word8 = 6435;

        Seq_addhi(segment_2, (void *)(uintptr_t)word5); 
        Seq_addhi(segment_2, (void *)(uintptr_t)word6);
        Seq_addhi(segment_2, (void *)(uintptr_t)word7); 
        Seq_addhi(segment_2, (void *)(uintptr_t)word8);

        Seq_addhi(um->memory_segments, segment_2);

        um->registers[4] = 2;
        um->registers[5] = 3;
        um->registers[6] = 854;

        segmented_store(um, 4, 5, 6);

        uint32_t updated_value2 = (uint32_t)(uintptr_t)Seq_get(segment_2, 3); 

        assert(updated_value2 == 854);
}

/* ensure all added instructions were added */
void load_add_test(UMstate um)
{
        for (int i = 0; i < Seq_length(um->instructions); i++) {
                void *raw = Seq_get(um->instructions, i);
                uint32_t my_word = (uint32_t)(uintptr_t)raw;

                printf("%x\n", my_word);
        }
}

/* multiple instructions added and checked with asserts */
/* from file.txt */
void multiple_words(UMstate um)
{
        void *raw1 = Seq_get(um->instructions, 0);
        uint32_t my_word1 = (uint32_t)(uintptr_t)raw1;

        void *raw2 = Seq_get(um->instructions, 1);
        uint32_t my_word2 = (uint32_t)(uintptr_t)raw2;

        void *raw3 = Seq_get(um->instructions, 2);
        uint32_t my_word3 = (uint32_t)(uintptr_t)raw3;

        void *raw4 = Seq_get(um->instructions, 3);
        uint32_t my_word4 = (uint32_t)(uintptr_t)raw4;

        uint32_t answer1 = (('1' << 24) | ('2' << 16) | ('3' << 8) | '4');
        uint32_t answer2 = (('5' << 24) | ('6' << 16) | ('7' << 8) | '8');
        uint32_t answer3 = (('1' << 24) | ('3' << 16) | ('5' << 8) | '7');
        uint32_t answer4 = (('2' << 24) | ('4' << 16) | ('6' << 8) | '8');

        assert(my_word1 == answer1);
        assert(my_word2 == answer2);
        assert(my_word3 == answer3);
        assert(my_word4 == answer4);

        assert(Seq_length(um->memory_segments) == 1);
        assert(Seq_length(um->instructions) == 4);
}



/* loaded file that had an opcode with halt */
void load_halt_test(UMstate um)
{
        void *raw = Seq_get(um->instructions, 0);
        uint32_t my_word = (uint32_t)(uintptr_t)raw;

        printf("%x\n", my_word);
}

/* checked if file loaded for load2.txt */
void load_file_test(UMstate um)
{
  
        void *raw = Seq_get(um->instructions, 0);
        uint32_t my_word = (uint32_t)(uintptr_t)raw; 

        uint32_t answer = (('1' << 24) | ('2' << 16) | ('3' << 8) | '4');

        assert(my_word == answer);
        // assert(Seq_length(memory_segments) == 1);

}

/* check um was correctly initialized */
void initialize_test(UMstate um)
{
        assert(um->program_counter == 0);
        assert(Seq_length(um->unmapped_ids) == 0);
        assert(um->registers[2] == 0);
        
}