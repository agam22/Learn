#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#define TAPE_SIZE 64 //size of the tape in the question
#define REQUIED_ARGUMENTS 2 // amonut of arguments that we need 
#define MIN_CAPACITY 100 // min capacity of the buffer. dynamically grows if needed.
#define TAPE_MAX_CELL 63 //last cell of the tape as defined
#define TAPE_MIN_CELL 0 //first cell of the tape as defined
#define SUCCESS_CODE 1 
#define FILE_SUCCESS_CODE 0
#define MULTI_FACTOR 2 //how much to increase the buffer
#define ERROR_CODE -1
#define FIRST_ARGUMENT 1
#define END_OF_STRING '\0'
#define READ_MODE "r"
#define SHIFT_RIGHT '>'
#define SHIFT_LEFT '<'
#define PRINT_TOKEN '.'
#define PLUS_TOKEN '+'
#define MINUS_TOKEN '-'

#define NEW_LINE_TOKEN 'n'
#define NEW_LINE "\n"

/*
Main interpreter function. soulotion for ex1.
input:
    arcg: number of arguments. should equals 2
    argv: name of the file which the function read the input from. 
**/
int interpreter(int , char *[]);

/** 
 * function to zero the tape.
 * input:
 *        array*: the tape itself. passed by ref since we change it (that means we pass the adress of the tape and not a copy of it)
 *        size: the size of the tape.
*/

int checkAndResize(int, int* , char**);


/*
function to secure the aruments for the main function. do some checks.
input:
        argc: amount of arguments for the main function. should be 2.
        argv: the filename. check wheater its a real file or not.
output:
       returns -1 (ERROR_CODE) if the function has failed.
       returns 0 (SUCCESS_CODE) if no errors has seen.
**/
int arguments_secure (int , char*[]);