#include "lbf.h"

int main(int argc, char *argv[])
{
    interpreter(argc, argv);
}

int interpreter(int argc, char *argv[])
{

    if (arguments_secure(argc, argv) == ERROR_CODE)
    {
        return ERROR_CODE;
    }

    FILE *fptr = fopen(argv[FIRST_ARGUMENT], READ_MODE);
    if (fptr == NULL)
    {
        printf("Error opening the file");
        return ERROR_CODE;
    }
    // initliaze some variables for the function to work
    unsigned char tape[TAPE_SIZE] = {0};
    size_t bufferIndex = 0;
    size_t tapeIndex = 0;
    int currentChar = END_OF_STRING; // int since fgetc function returns int and not a char.
    size_t tapePointer = 0;
    int counter = 0;             // keep tracking of the buffer size. using this variable, we make sure that we dont exceed the size of the buffer.
    int capacity = MIN_CAPACITY; // buffer capacity. dynamiclly grows.
    char *temp = malloc(capacity * sizeof(char));

    if (temp == NULL)
    {
        printf("Malloc has been failed");
        return ERROR_CODE;
    }
    char *buffer = temp;

    

    // read char by char from the file. put it in the buffer.
    while (currentChar != EOF)
    {
        if (checkAndResize(counter, &capacity, &buffer) == ERROR_CODE)
        {
            free(buffer);
            fclose(fptr);
            return ERROR_CODE;
        }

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

    if (fclose(fptr) != FILE_SUCCESS_CODE)
    {
        perror("Error closing file");
        return ERROR_CODE;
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
        }
        tapeIndex++;
    }

    free(buffer);
    return SUCCESS_CODE;
}



int checkAndResize(int counter, int *io_capacity, char **io_buffer)
{
    if (io_buffer == NULL)
    {
        printf("Buffer cant be null");
        return ERROR_CODE;
    }
    if (counter >= *io_capacity - 1)
    {
        *io_capacity *= MULTI_FACTOR;
        char *temp = realloc(*io_buffer, *io_capacity * sizeof(char)); // temp pointer to not ruin the original pointer in case of failure
        if (temp == NULL)                                              // if the realloc failed
        {
            printf("Error Allocating buffer");
            return ERROR_CODE;
        }
        *io_buffer = temp;
    }
    return SUCCESS_CODE;
}

int arguments_secure(int argc, char *argv[])
{
    if (argc != REQUIED_ARGUMENTS) // checks if we have the exact number of arguments
    {
        printf("Not a suitable amount of  arguments");
        return ERROR_CODE;
    }
    if (argv[FIRST_ARGUMENT] == NULL) // checks if we have the exact number of arguments
    {
        printf("Cant enter a null input ");
        return ERROR_CODE;
    }
    size_t length = strlen(argv[FIRST_ARGUMENT]);

    if (length < 4 ||
        argv[FIRST_ARGUMENT][length - 1] != 'f' ||
        argv[FIRST_ARGUMENT][length - 2] != 'b' ||
        argv[FIRST_ARGUMENT][length - 3] != 'l' ||
        argv[FIRST_ARGUMENT][length - 4] != '.')
    {
        printf("Not a valid filetype");
        return ERROR_CODE;
    }
    return SUCCESS_CODE;
}
