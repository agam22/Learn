#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#define TAPE_SIZE 64 //size of the tape in the question
#define REQUIED_ARGUMENTS 2 // amonut of arguments that we need 
#define MIN_CAPACITY 100 // min capacity of the buffer. dynamically grows if needed.
#define TAPE_MAX_CELL 63
#define TAPE_MIN_CELL 0
#define NO_ERROR_CODE 0
#define SUCC_CODE 1
#define MULTI_FACTOR 2 
#define ERROR_CODE -1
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
void initTape(char* , int);
int checkAndResize(int, int* , char**);
int arguments_secure (int , char*[]);