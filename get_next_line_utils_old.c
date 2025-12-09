#include "get_next_line.h"
#include <stdio.h>

int	ft_strlen(char *s)
{
	int	index;

	index = 0;
	while (s[index])
	{
		index++;
	}
	return (index);
}

int get_n_index(char *str)
{
	int i;
	
	i = 0;
	while (str[i] && str[i] != '\n')
		i ++;
	if (i < ft_strlen(str))
		return (i);
	return (-1);
}

void free_and_cat (char **dest, char **src)
{
	char *temp;
	int length;
	int index;
	int j;

	if (*dest == NULL)
	{
		free_and_allocate(dest, src);
		return;
	}
	length = ft_strlen(*dest) + ft_strlen(*src);
	temp = malloc(length + 1);
	index = 0;
	while (index < ft_strlen(*dest))
	{
		temp[index] = (*dest)[index];
		index ++;
	}
	j = 0;
	while (j + index < length)
	{
		temp[j + index] = (*src)[j];
		j ++;
	}
	temp[j + index] = '\0';
	free_and_allocate(dest, &temp);
	free(*src);
	*src = NULL;
	return;
}

void split_by_n(char **buff_one, char **buff_two, char **total, int index)
{
	char *temp;
	int i;
	int j;

	if (*buff_two != NULL)
	{
		free(*buff_two);
		*buff_two = NULL;
	}
	i = 0;
	temp = malloc(index + 2);
	*buff_two = malloc(ft_strlen(*total) - index + 1);
	if (temp == NULL || buff_two == NULL)
	{
		free(*total);
		*total = NULL;
	}
	while (i < index)
	{
		temp[i] = (*total)[i];
		i ++;
	}
	temp[i] = '\0';
	free_and_cat(buff_one, &temp);
	//printf("buff one updated, new value: %s", *buff_one);
	j = i;
	while ((*total)[i])
	{
		(*buff_two)[i - j] = (*total)[i];
		i ++;
	}
	(*buff_two)[i - j] = '\0';
	//printf("buff_two updated, new value: %s", *buff_two);
	free(*total);
	*total = NULL;
	return;
}

void free_and_allocate(char **dest, char **temp)
{
    int new_length;
    int index;

	//printf("Initial values in free and alloc %s, %s", *dest, *temp);
	index = 0;
	if (*dest)
	{
        free(*dest);
		*dest = NULL;
	}
	if (!temp || !*temp)
		return;
    new_length = ft_strlen(*temp);
	if (new_length == 0)
	{
		free(*temp);
		*temp = NULL;
		return;
	}
    (*dest) = malloc(new_length + 1);
    if ((*dest) == NULL)
    {
        free(*temp);
		*temp = NULL;
        return ;
    }
    while ((*temp)[index])
    {
		(*dest)[index] = (*temp)[index];
        index ++;
    }
	(*dest)[index] = '\0';
    free(*temp);
	*temp = NULL;
    return;
}