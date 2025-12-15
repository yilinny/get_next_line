#include "get_next_line.h"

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

void	extract_line(char **new_line_buff, char *buffer)
{
	char	*new_line;
	int		i;
	int		end_index;

	end_index = get_n_index(buffer);
	new_line = malloc(end_index + 2);
	if (!new_line)
		return;
	i = 0;
	while (i <= end_index)
	{
		new_line[i] = buffer[i];
		i ++;
	}
	new_line[i] = '\0';
	str_join_free(new_line_buff, &new_line);

}

void	store_remaining(char **buffer, char **remaining)
{
	char	*new_remain;
	int		i;
	int		j;
	int		end_index;

	end_index = get_n_index(*buffer);
	i = 0;
	while ((*buffer)[i])
		i ++;
	new_remain = malloc(i - end_index);
	i = end_index + 1;
	j = 0;
	while ((*buffer)[i + j])
	{
		new_remain[j] = (*buffer)[i + j];
		j ++;
	}
	if (j == 0)
		new_remain = NULL;
	else
		new_remain[j] = '\0';
	if (*remaining)
		free(*remaining);
	*remaining = new_remain;
	free(*buffer);
}

static char		*string_cat(char *s1, char *s2)
{
	char *temp;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (s1 && s1[i])
		i ++;
	while (s2 && s2[j])
		j ++;
	temp = malloc(i + j + 1);
	if (!temp)
		return (NULL);
	j = 0;
	while (j < i)
	{
		temp[j] = (s1)[j];
		j++;
	}
	i = 0;
	while (s2[i])
		temp[j++] = s2[i++];
	temp[j] = '\0';
	return(temp);
}

void	str_join_free(char **dest, char **src)
{
	char	*temp;
	int		i;

	if (!src || !(*src) || !dest)
		return;
	temp = string_cat(*dest, *src);
	if (*dest)
		free(*dest);
	*dest = temp;
	free(*src);
	*src = NULL;	
}
