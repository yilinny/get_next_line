#include "get_next_line.h"

static char *read_to_buffer(int fd)
{
	int		read_bytes;
	char	*read_stuff;

	read_stuff = malloc(BUFFER_SIZE + 1);
	read_bytes = read(fd, read_stuff, BUFFER_SIZE);
	if (read_bytes <= 0)
	{
		free(read_stuff);
		return (NULL);
	}
	read_stuff[read_bytes] = '\0';
	return (read_stuff);
}


char *get_next_line(int fd)
{
	static char	*remaining;
	char		*new_line;
	char		*working_buff;

	new_line = NULL;
	working_buff = NULL;
	if (remaining && get_n_index(remaining) != -1)
		str_join_free(&working_buff, &remaining);
	else
	{
		str_join_free(&new_line, &remaining);
		working_buff = read_to_buffer(fd);
	}
	if (!working_buff)
		return(new_line);
	while (working_buff && get_n_index(working_buff) == -1)
	{
		str_join_free(&new_line, &working_buff);
		working_buff = read_to_buffer(fd);
		if (!working_buff)
			return (new_line);
	}
	extract_line(&new_line, working_buff);
	store_remaining(&working_buff, &remaining);
	return(new_line);
}
