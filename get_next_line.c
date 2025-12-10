#include "get_next_line.h"

char *get_next_line(int fd)
{
	static char	*remaining;
	char		*new_line;
	char		*working_buff;
	char		*temp;
	int			end;

	if (remaining)
	{
		end = get_n_index(remaining);
		if (end != -1)
		{
			new_line = extract_line(remaining, end);
			temp = remaining;
			remaining = store_remaining(temp, end);
			free(temp);
			return(new_line);
		}
		str_join_free(&new_line, &remaining);
		free(remaining);
	}
	working_buff = read_to_buffer(fd);
	if (!working_buff)
		return (NULL);
	end = get_n_index(working_buff);
	new_line = extract_line(working_buff, end);
	free(remaining);
	remaining = store_remaining(working_buff, end);
}
