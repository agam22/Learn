#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#define ENDOFSTRING '\0'
#define ENDOFLINE '\n'
#define TARGET_CHAR 'n'
#define SEC_TARGAT_CHAR 'N'
#define MAX_STRINGS 10
#define INIT_LINE_LENGTH 10
#define INIT_WORD_SIZE 50
#define BACK_SLASH '\\'
#define TAB '\t'
#define NEWLINE 'n'

void initCounter();

int main()
{
    initCounter();
}

void initCounter()
{
    int lineCapacity = INIT_LINE_LENGTH;
    int wordsCapacity = 10;
    int inWordCapacity = 10;
    int count = 0;
    int usage = 0;
    char *line = malloc(INIT_LINE_LENGTH * sizeof(char));
    // read input from the user
    printf("enter a string: %c", ENDOFLINE);
    while (1)
    {
        line[usage] = getchar();
        if (line[usage] == '\n' || line[usage] == EOF)
        {
            line[usage] = '\0';
            break;
        }
        usage++;
        if (usage >= lineCapacity)
        {
            lineCapacity *= 2;
            line = realloc(line, lineCapacity);
        }
    }
    // iterate through the string and search for words that starts witn the target char - n
    char **output = malloc(wordsCapacity * sizeof(*output));
    for (int i = 0; i < strnlen(line, usage); i++)
    {
        if (
            ((line[i - 1] == ENDOFLINE || line[i - 1] == ' ') && line[i] == TARGET_CHAR && line[i] != ENDOFSTRING) ||
            (i == 0 && line[0] == TARGET_CHAR) ||
            (line[i - 1] == BACK_SLASH && (line[i] == NEWLINE || line[i] == TAB)&&line[i+1]==TARGET_CHAR))
        //   if ( (line[i]==ENDOFLINE || line[i] == ' ' ) && line[i + 1] == TARGET_CHAR && line[i] != ENDOFSTRING || (i==0 &&  line[0]== TARGET_CHAR) || (line[i-1]==BACK_SLASH && (line[i]==TAB||line[i]==NEWLINE) &&line[i+1]==TARGET_CHAR) )
        {
            if (count >= wordsCapacity)
            { // checks if we need to extend our words array
                wordsCapacity *= 2;
                output = realloc(output, wordsCapacity * sizeof(*output));
            }
            // i++;
            int j = 0;                                                                                                                                       // index to iterate the word itself
            output[count] = malloc(INIT_WORD_SIZE * sizeof(char));                                                                                           // allocate space for the word
            while (line[i] != ' ' && line[i]!=TAB&& line[i] != ENDOFLINE && line[i] != ENDOFSTRING && !(line[i] == '\\' &&  line[i + 1] == NEWLINE)) // put the word which starts with n in the output array
            {
                // printf("%c\n" , line[i]);
                if (j >= inWordCapacity) // checks if the size of the word is too big and we need to extend it
                {
                    inWordCapacity *= 2;
                    output[count] = realloc(output[count], inWordCapacity);
                }
                if (line[i-1]!=BACK_SLASH)
                output[count][j++] = line[i]; // put the letters inside the array
                printf("output[%d][%d] = %c\n", count, j - 1, line[i]);
                i++;
            }
            output[count][j] = ENDOFSTRING; // put the end of string
            count++;                        // mark that one word has been added
        }
    }


    //loop for print the array
    for (int i = 0; i < count; i++)
    {
        printf(" ");
        printf("%s", output[i]);
    }

    free(line);
    free(output);
}