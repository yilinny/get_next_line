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

char *store_remaining(char *buffer, int end_index)
{
	char	*new_remain;
	int		i;
	int		j;

	i = 0;
	while (buffer[i])
		i ++;
	new_remain = malloc(i - end_index);
	i = end_index + 1;
	j = 0;
	while (buffer[i + j])
	{
		new_remain[j] = buffer[i + j];
		j ++;
	}
	new_remain[j] = '\0';
	return (new_remain);
}
void	str_join_free(char **dest, char **src)
{
	char	*temp;
	int		j;
	int		i;

	j = 0;
	i = 0;
	while ((*dest)[j])
		j ++;
	while ((*src)[i])
		i ++;
	temp = malloc(j + i + 1);
	if (!temp)
		return;
	while (j < i)
	{
		temp[j] = (*dest)[j];
		j++;
	}
	i = 0;
	while ((*src)[i])
		temp[j++] = (*src)[i++];
	temp[j] = '\0';
	if (*dest)
		free(*dest);
	*dest = temp;
}
