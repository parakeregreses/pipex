#include "pipex.h"

int	ft_isfile2(int argc, char **argv)
{
	if (access(argv[argc - 1],F_OK|W_OK|R_OK)==0)
		return (TRUE);
	return (FALSE);
}