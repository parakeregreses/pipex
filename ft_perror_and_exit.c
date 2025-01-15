#include "pipex.h"

void	ft_perror_and_exit(char *error)
	{
		perror(error);
		exit(EXIT_FAILURE);
	}