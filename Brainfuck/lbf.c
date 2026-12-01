#include "lbf.h"

int main(int argc, char *argv[])
{
    interpreter(argc, argv);
}



int interpreter(int argc, char *argv[])
{

    if(arguments_secure(argc, argv) == ERROR_CODE)
    {
        return ERROR_CODE;
    }
   

    FILE *fptr = fopen(argv[1], READ_MODE);
    if (fptr == NULL)
    {
        printf("Error opening the file");
        return ERROR_CODE;
    }
    //initliaze some variables for the function to work
    unsigned char tape[TAPE_SIZE]; 
    int bufferIndex = 0;
    int tapeIndex = 0; 
    int currentChar = END_OF_STRING; //int since fgetc function returns int and not a char.
    int tapePointer = 0;
    int counter = 0;  //keep tracking of the buffer size. using this variable, we make sure that we dont exceed the size of the buffer.
    int capacity = MIN_CAPACITY; //buffer capacity. dynamiclly grows.
    char *temp = malloc(capacity * sizeof(char));
    if (temp==NULL)
    {
        printf("Malloc has been failed");
        return ERROR_CODE;
    }
    char* buffer = temp;

    initTape(tape, TAPE_SIZE);

    // read char by char from the file. put it in the buffer.
    while (currentChar != EOF)
    {
       checkAndResize(counter, &capacity, &buffer);


        currentChar = fgetc(fptr);
        if (currentChar != EOF)
        {
            buffer[bufferIndex] = (char)currentChar;
        }
        // printf("%c", buffer[bufferIndex]);
        bufferIndex++;
        counter++;
    }
    buffer[counter] = END_OF_STRING;

    // closing the file

    if (fclose(fptr) != NO_ERROR_CODE)
    {
        perror("Error closing file");
        return 1;
    }

    // iterate through the tape and choose what to do
    while (tapeIndex < counter)
    {
        currentChar = buffer[tapeIndex];
        switch (currentChar)
        {
        case SHIFT_RIGHT:
            if (tapePointer == TAPE_MAX_CELL)
            {
                tapePointer = TAPE_MIN_CELL;
            }
            else
                tapePointer++;
            break;
        case SHIFT_LEFT:
            if (tapePointer == TAPE_MIN_CELL)
            {
                tapePointer = TAPE_MAX_CELL;
            }
            else
                tapePointer--;
            break;
        case PLUS_TOKEN:
            tape[tapePointer]++;
            break;
        case MINUS_TOKEN:
            tape[tapePointer]--;
            break;
        case PRINT_TOKEN:
            printf("%c", tape[tapePointer]);
            break;
        case NEW_LINE_TOKEN:
            printf(NEW_LINE);
            break;
        }
        tapeIndex++;
    }

    free(buffer);
}


/** 
 * function to zero the tape.
 * input:
 *        array*: the tape itself. passed by ref since we change it (that means we pass the adress of the tape and not a copy of it)
 *        size: the size of the tape.
*/
void initTape(char *array, int size)
{
    for (int i = 0; i < size; i++)
    {
        array[i] = 0;
    }
}

/**
 * function to check the size of the buffer which stores the file data. if we notice that the size is too big, then realloc it using realloc function. 
 * again, passed by refrence and not by value becuse we change the buffer.
 * intput:
 *          counter: the size of the buffer.
 *          capacity: current capacity of the buffer. this variable also changes.
 *          buffer: the buffer.
 * 
 * output: SUCC_CODE = 1 if the function succssed. otherwise, returns -1 (ERROR_CODE)
 */
int checkAndResize(int counter, int* capacity, char **buffer)
{
    if (counter >= *capacity - 1)
    {
        *capacity *= MULTI_FACTOR;
        char *temp = realloc(*buffer, *capacity * sizeof(char)); //temp pointer to not ruin the original pointer in case of failure
        if (temp == NULL) //if the realloc failed
        {
            printf("Error Allocating buffer");
            return ERROR_CODE;
        }
        *buffer = temp;
    }
    return SUCC_CODE;
}


/*
function to secure the aruments for the main function. do some checks.
input:
        argc: amount of arguments for the main function. should be 2.
        argv: the filename. check wheater its a real file or not.
output:
       returns -1 (ERROR_CODE) if the function has failed.
       returns 0 (NO_ERROR_CODE) if no errors has seen.
**/

int arguments_secure(int argc, char *argv[])
{
     if (argc != REQUIED_ARGUMENTS)   //checks if we have the exact number of arguments
    {
        printf("Not a suitable amount of  arguments");
        return ERROR_CODE;
    }
    if (argv[1] == NULL)   //checks if we have the exact number of arguments
    {
        printf("Cant enter a null input ");
        return ERROR_CODE;
    }
}
    
    
    



    
