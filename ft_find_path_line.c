#include <stdio.h>
#include "pipex.h"

char *ft_find_path_line(char **envp)
{
	int i;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return(envp[i]);
		i++;
	}
	return (NULL);
}