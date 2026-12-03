#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int travel(char *program, char *wps)
{
    int dist = 0;
    int wp_ct = 0;
    int n = strlen(program);
    char cur;

    for (int i = 0; i < n-1; ++i)   // subtract 1 bc of \n
    {
        cur = program[i];
        //printf("cur: %c\n", cur);
        do
        {
            //printf("at: %c\n", wps[wp_ct]);
            ++dist;
            ++wp_ct;
            wp_ct %= 6;
        }
        while (cur != wps[wp_ct]);
    }
    return dist;
    
}

int main(int argc, char *argv[])
{
    if (argc != 2)  /* need to have a file */
    {
        fprintf(stderr, "Usage: ./a.out <input_file>\n");
        return 1;
    }

    // open file, argv[argc-1] is the file name
    FILE *f;

    if ((f = fopen(argv[argc-1], "r")) == NULL)
    {
        fprintf(stderr, "Error: couldn't read file %s\n", argv[argc-1]);
        return 1;
    }

    char program[1200];
    char waypoints[] = "roygbv";

    // read from file 
    if (fgets(program, sizeof(program), f) != NULL)
    {
        printf("we got the line\n");
    }

    printf("%d\n", travel(program, waypoints));

    return 0;
}
