#DESCRIPTION

Get Next Line reads a text file, one line at a time. Repeated calls to Get Next Line via a loop allows for the text file to be printed one line at a time, with the returning line including the \n character. 

#DESIGN CHOICES
The main get next line function works as follows:
- It first declars a static char "remaining", where the remainder of the line (after the new line character) is stored
- It searches "remaining" for a newline character. If present, it extracts the portion up to the newline, updates remaining and returns it. 
- If not, remaining is all put into new_line buffer. 
- The file is then read by the specified buffer size until a newline is encoutered. With each call, characters read is appended to the newline buffer
- str_join_free allows for this appending to occur via dynamically allocating the memory required and freeing the previous allocated memory. 
- If EOF is reached before a newline character, the newline buffer is returned. 
- When a newline is found, extract_line appends character up to the new_line to the newline buffer. 
- Store remaining places the characters after the newline into the static remaining buffer. 

#INSTRUCTION
To use your main function with the progam, compile as follows:

cc -Wall -Wextra -Werror ./<main-file>.c ./get_next_line.c ./get_next_line_utils.c -o <program-name>.exe

Or, with a specified buffer size. The buffer size is set to 42 as standard 
cc -Wall -Wextra -Werror -D BUFFER_SIZE=<BUFFER_SIZE> ./<main-file>.c ./get_next_line.c ./get_next_line_utils.c  -o <program-name>.exe

Then run the program with 
./<program-name>.exe

Please note get next line only reads a line. To read and print the whole file line by line, your main file should have a for loop calling on the function repeatedly. eg. 

while (get_next_line(fd) != NULL)
{
	char * string;
	string = get_next_line(fd);
	printf(%s, string);
	free(string);
}

get_next_line returns a string which is malloc-ed. It is the responsbility of the caller to free the allocated memory. 

#RESOURCES
Linux Manual was used to understand the read, write, open and close functions. 
Whilst write, open and close was not used in the GNL code, it was used to generate test cases for the project. 
ChatGPT was used to help generate test edge cases for GNL. 