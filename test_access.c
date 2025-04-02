#include "pipex.h"
#include <stdio.h>

void	test_access(char *pathname)
{	
	if (access(pathname,F_OK|R_OK) == 0)
		printf("ok");
	else
		printf("nooo");
}

int main(void)
{
	test_access("file1");
}