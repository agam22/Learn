#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

int main(){
    int usage = 0;
    int capacity = 10;
    char *line = malloc(10 * sizeof(char));
    
    while(1) {
        line[usage] = getchar();
        if (line[usage] == '\n' || line[usage] == EOF) {
            line[usage] = '\0';
            break;
        }
        usage++;
        if (usage>=capacity)
        {
            line = realloc (line, capacity*2);
            capacity *= 2;
        }
    }

    
    for(int i =0; i<usage; i++)
    {
        printf("%c", line[i]);
    }
        
    return 0;


}