#include <stdio.h>
#include "pipex.h"

int	ft_find_path_line(char **envp)
{
	int i;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return(i);
		i++;
	}
	return (-1);
}