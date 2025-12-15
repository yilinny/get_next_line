#ifndef BUFFER_SIZE
#define BUFFER_SIZE 42
#endif
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd);
void	extract_line(char **new_line, char *buffer);
void	store_remaining(char **buffer, char **remainer);
void	str_join_free(char **dest, char **src);
int		get_n_index(char *str);