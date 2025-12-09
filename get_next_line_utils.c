#include "get_next_line.h"

char *read_to_buffer(int fd)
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

int	get_n_index(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i ++;
	}
	return (-1);	
}

char *extract_line(char *buffer, int end_index)
{
	char	*new_line;
	int		i;
	
	new_line = malloc(end_index + 2);
	if (!new_line)
		return (NULL);
	i = 0;
	while (i <= end_index)
	{
		new_line[i] = buffer[i];
		i ++;
	}
	new_line[i] = '\0';
	return(new_line);
}

void store_remaining(char *buffer, int end_index, char **remaining)
{
	char *new_remain;
	new_remain = malloc()
	//assign string to new_remain
	//free(*remaining)
	//*remaining = new_remain;
	//free(new_remain)
}