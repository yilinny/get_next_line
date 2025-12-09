
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#include "get_next_line.h"


char *write_string= "Mr Broccoli is so cute.\n\n\nhi";

int  main (void)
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
	printf("File created \nFile Descriptor: %d\n", fd);
	bytes = write(fd, write_string, strlen(write_string));
	if (bytes == -1)
		printf("\nError writing to file, %s", strerror(errno));
	printf("\n%d bytes written.", bytes);
	close(fd);
	
	fd = open("./test1.txt", O_RDWR);
	if (fd == -1 )
	{
		printf("Error reading file %s.", strerror(errno));
		return (0);
	}
	printf("\nFile opened for reading \nFile Descriptor: %d", fd);
	while (read_buff != NULL)
	{
		read_buff = get_next_line(fd);
		printf("\nContent read: %s", read_buff);
		free(read_buff);
	}
	close(fd);
	return(1);
}