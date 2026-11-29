#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#define TAPE_SIZE 64
#define MIN_ARGUMENTS 2
#define MIN_CAPACITY 100

int main(int argc, char *argv[])
{

    if (argc < MIN_ARGUMENTS)
    {
        printf("Not enough arguments");
        return 0;
    }

    FILE *fptr = fopen(argv[1], "r");
    if (fptr == NULL)
    {
        perror("Error opening the file");
    }
    unsigned char tape[TAPE_SIZE];
    int i = 0;
    int j = 0;
    int ch = '\0';
    int p = 0;
    int counter = 0;
    int capacity = MIN_CAPACITY;
    char *buffer = malloc(capacity);

    for (int k = 0; k < TAPE_SIZE; k++)
    {
        tape[k] = 0;
    }

    while (ch != EOF)
    {
        if (counter >= capacity - 1)
        {
            capacity *= 2;
            buffer = realloc(buffer, capacity);
        }
        ch = fgetc(fptr);
        buffer[i] = ch;
        i++;
        counter++;
    }
    while (j < counter)
    {
        ch = buffer[j];

        switch (ch)
        {
        case '>':
            if (p == 63)
            {
              //  printf("%d" , p);
                p = 0;
            }
            else
                p++;
            break;
        case '<':
            if (p == 0)
            {
                p = 63;
            }
            else
                p--;
            break;
        case '+':
            tape[p]++;
            break;
        case '-':
            tape[p]--;
            break;
        case '.':
            printf("%c", tape[p]);
            break;
        case 'n':
            printf("\n");
            break;
        }
        j++;
    }

    if (fclose(fptr) != 0)
    {
        perror("Error closing file");
        return 1;
    }

    free(buffer);
    return 0;
}

void Interpreter()
{
}