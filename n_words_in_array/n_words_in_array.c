#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#define ENDOFSTRING '\0'
#define ENDOFLINE '\n'
#define TARGET_CHAR 'n'
#define SEC_TARGAT_CHAR 'N'
#define INIT_MAX_STRINGS 10
#define INIT_LINE_LENGTH 10
#define INIT_WORD_SIZE 50
#define BACK_SLASH '\\'
#define TAB '\t'
#define NEWLINE 'n'

void initCounter();
int searchInArray(char *, char **, int);
void initArray(int *, int);
void initArray(int *, int);

int main()
{
    initCounter();
}

void initCounter()
{
    int *numOfOcc = malloc(INIT_MAX_STRINGS * sizeof(int));
    int lineCapacity = INIT_LINE_LENGTH;
    int wordsCapacity = INIT_MAX_STRINGS;
    int inWordCapacity = INIT_MAX_STRINGS;
    int count = 0;
    int index = 0;
    int usage = 0;
    char *line = malloc(INIT_LINE_LENGTH * sizeof(char));
    char *tempWord = malloc(INIT_WORD_SIZE * sizeof(char));
    int uniqueWords = 0;

    initArray(numOfOcc, INIT_MAX_STRINGS);

    printf("enter a string: %c", ENDOFLINE);
    while (1)
    {
        line[usage] = getchar();
        if (usage >= 3)
        {
            if (line[usage - 1] == 'd' && line[usage - 2] == 'n' && line[usage - 3] == 'e')
            {
                line[usage] = '\0';
                break;
            }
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
            (line[i - 1] == BACK_SLASH && (line[i] == NEWLINE || line[i] == TAB) && line[i + 1] == TARGET_CHAR))

        {
            if (count >= wordsCapacity)
            { // checks if we need to extend our words array
                wordsCapacity *= 2;
                output = realloc(output, wordsCapacity * sizeof(*output));
            }
            // i++;
            int j = 0; // index to iterate the word itself
            inWordCapacity = INIT_WORD_SIZE;
            output[count] = malloc(INIT_WORD_SIZE * sizeof(char)); // allocate space for the wor
            tempWord = malloc(INIT_WORD_SIZE * sizeof(char));

            while (line[i] != ' ' && line[i] != TAB && line[i] != ENDOFLINE && line[i] != ENDOFSTRING && !(line[i] == '\\' && line[i + 1] == NEWLINE)) // put the word which starts with n in the output array
            {
                if (j + 1 >= inWordCapacity) // checks if the size of the word is too big and we need to extend it
                {
                    inWordCapacity *= 2;
                    output[count] = realloc(output[count], inWordCapacity);
                    numOfOcc = realloc(numOfOcc, inWordCapacity * sizeof(int));
                    tempWord = realloc(tempWord, inWordCapacity);
                }
                if (line[i - 1] != BACK_SLASH)
                {
                    tempWord[j++] = line[i];
                }
                i++;
            }
            tempWord[j] = ENDOFSTRING;
            index = searchInArray(tempWord, output, count);
            if (index >= 0)
            {
                numOfOcc[index]++;
                free(output[count]);
            }
            else
            {
                strcpy(output[count], tempWord);
                numOfOcc[count] = 1;
                count++;
            }
            free(tempWord);
        }
    }
    printf(" count is : %d\n", count);
    for (int i = 0; i < count; i++)
    {
        printf("  the word is: %s and occours: %d times \n  ", output[i], numOfOcc[i]);
    }

    free(line);
    free(output);
    free(numOfOcc);
}

int searchInArray(char *word, char **array, int size)
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp(word, array[i]) == 0)
        {
            return i;
        }
    }
    return -1;
}

void initArray(int *array, int size)
{
    for (int i = 0; i < size; i++)
    {
        array[i] = 0;
    }
}

void printArray(char *array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%c", array[i]);
    }
}