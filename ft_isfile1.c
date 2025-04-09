#include "pipex.h"

int	ft_isfile1(char **argv, int here_doc)
{
	if (here_doc == TRUE)
		return (TRUE);
	if (access(argv[1],F_OK|R_OK) == 0)
		return (TRUE);
	printf("wrong file\n");
	return (FALSE);
}