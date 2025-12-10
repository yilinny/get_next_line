#ifndef BUFFER_SIZE
#define BUFFER_SIZE 100
#endif
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd);
char	*read_to_buffer(int fd);
char	*extract_line(char *buffer, int end_index);
char	*store_remaining(char *buffer, int end_index);
void	str_join_free(char **dest, char **src);
int		get_n_index(char *str);