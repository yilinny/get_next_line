#include "get_next_line.h"
#include <stdio.h>

char *get_next_line(int fd)
{
    static char *remaining;
    char *new_line;
    char *read_stuff;
    int index;
    int read_bytes;

    new_line = NULL;
    read_stuff= NULL;
    if (remaining && *remaining)
    {
        index = get_n_index(remaining);
        if (index != -1)
        {
            free_and_allocate(&read_stuff, &remaining);
            split_by_n(&new_line, &remaining, &read_stuff, index);
            return(new_line);
        }
        free_and_allocate(&new_line, &remaining);
    }
    read_stuff = malloc(BUFFER_SIZE + 1);
    if (!read_stuff)
        return(NULL);
    read_bytes = read(fd, read_stuff, BUFFER_SIZE);
    if (read_bytes <= 0)
    {
        free(read_stuff);
        return(new_line);
    }
    read_stuff[read_bytes] = '\0';
    index = get_n_index(read_stuff);
    if (index == -1)
    {
        free_and_cat(&new_line, &read_stuff);
        return(new_line);
    }
    split_by_n(&new_line,&remaining, &read_stuff, index);
    return (new_line);
}
