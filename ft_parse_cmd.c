#include "pipex.h"

ft_parse_cmd(int argc, char **argv, int here_doc, char **envp)
{
	int	i;

	i = 2 + here_doc;
	while (i < argc)
	{
		if (ft_ispathcmd(argv[i], envp) == FALSE)
			return (FALSE);
		i++;
	}
	return (TRUE);
}