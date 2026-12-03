#include <stdlib.h>
#include <stdio.h>

typedef struct id
{
    int id;
    int ct;
} Id;


int cmp(const void *a, const void *b)
{
    Id x = *(const Id *)a;
    Id y = *(const Id *)b;

    if (x.ct < y.ct)
        return -1;
    if (x.ct > y.ct)
        return 1;
    return 0;
}

int find_most_common(int *ids, int n, int maximum)
{
    Id map[maximum+1];
    for (int i = 0; i < maximum+1; ++i)
    {
        map[i].id = 0;
        map[i].ct = 0;
    }

    for (int i = 0; i < n; ++i)
    {
        if (map[ids[i]].id == 0 && map[ids[i]].ct == 0)
        {
            map[ids[i]].id = ids[i];
            map[ids[i]].ct = 1;
        }
        else
        {
            map[ids[i]].ct++;
        }
    }
    
    qsort(map, maximum+1, sizeof(Id), cmp);

    int j = 0;

    while (map[j].id == 0)
        ++j;

    return map[j].id * map[j+1].id * map[j+2].id;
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

    // make list of instructions (input is 4269 lines)
    int ids[2000];
    int maximum = 0;
    int id;
    int n = 0;

    // read from file 
    while (fscanf(f, "%d\n", &id) == 1)
    {
        if (id > maximum)
            maximum = id;
        ids[n++] = id;
    }
    fclose(f);

    printf("%d\n", find_most_common(ids, n, maximum));


    return 0;
}
