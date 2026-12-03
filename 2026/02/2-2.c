#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct prog
{
    char c;
    int ct;
} Prog;

char find_furthest(Prog *p, char cur, char *wps)
{

    return 'a';
}

int travel(char *program, char *wps)
{
    int dist = 0;
    int wp_ct = 0;
    int n = strlen(program);
    char cur;

    // make the struct
    Prog p[strlen(wps)];

    for (int i = 0; i < strlen(wps); ++i)
    {
        p[i].c = wps[i];
        p[i].ct = 0;
    }

    for (int i = 0; i < n-1; ++i)   // subtract 1 bc of \n
    {
        char target = program[i];
        char *ptr = strchr(wps, target);
        int ind;
        if (ptr != NULL)
        {
            ind = ptr - wps;
            p[ind].ct++;
        }
    }

    cur = find_furthest(p, 'r', wps);
    for (int i = 0; i < n-1; ++i)   // subtract 1 bc of \n
    {
        do
        {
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
