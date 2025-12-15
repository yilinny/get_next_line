
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#include "get_next_line.h"


int  testing(char *write_string)
{	
	int bytes;
	int read_bytes;
	char *read_buff;
	int fd = open("test1.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
	if (fd == -1 )
	{
		printf("Error creating file %s.", strerror(errno));
		return (0);
	}
	//printf("File created \nFile Descriptor: %d\n", fd);
	bytes = write(fd, write_string, strlen(write_string));
	if (bytes == -1)
		printf("\nError writing to file, %s", strerror(errno));
	//printf("\n%d bytes written.", bytes);
	close(fd);
	
	fd = open("./test1.txt", O_RDWR);
	if (fd == -1 )
	{
		printf("Error reading file %s.", strerror(errno));
		return (0);
	}
	//printf("\nFile opened for reading \nFile Descriptor: %d", fd);
	while (read_buff != NULL)
	{
		read_buff = get_next_line(fd);
		printf("Content read: %s", read_buff);
		free(read_buff);
	}
	close(fd);
	printf("\n");

	//pipe test here 
	int pipefd[2];

	if (_pipe(pipefd, 4096, _O_BINARY) == -1)
	{
		perror("pipe");
		return -1;
	}
	write(pipefd[1], write_string, strlen(write_string));
	close(pipefd[1]);
	read_buff= malloc(1);
	while(read_buff!= NULL)
	{
		read_buff = get_next_line(pipefd[0]);
		printf("Pipe Content read: %s", read_buff);
		free(read_buff);
	}
	return(1);
}

int main(void)
{
	char	*test_strings[11] = {
		"",
		"\n", 
		"\n\n\n",
		"hello",
		"line1\nline2\nline3",
		"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n",
		"short\nveryveryveryverylonglineeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee\nx\n",
		"abc\0def\n",
		"line1\n\n\nline4\n",
		"\t\tline with tabs\n!@#$^&*()_+{}\n中文测试行\n",
		"hello\r\nworld\r\n"
	};
	int i;
	i = 0;
	while (i < 11)
	{
		printf("\n\n****Testing: %s****", test_strings[i]);
		testing(test_strings[i]);
		i ++;
	}
}