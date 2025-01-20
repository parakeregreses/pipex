#include "pipex.h"

int	main(void)
{
	int	fd;

	fd = open("file1", O_WRONLY);
	printf("close = %i", close(fd));
	printf("close = %i", close(fd));
}