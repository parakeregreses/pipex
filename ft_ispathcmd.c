#include "pipex.h"

char *ft_findpathline(char **envp)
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
char	**ft_findpath(char **envp)
{
	char	*pathline;
	char	**path

	pathline = ft_findpathline(envp);
	if (pathline == NULL)
		return (NULL);
	
	paths = ft_split(pathline, ':');
}
char *ft_ispathcmd(char *cmd, char **envp)
{
	char	**paths;
	char	*path;
	char	*cmdi;
	int		i;

	i = 0;
	paths = ft_findpath(envp);
	while (paths[i] != NULL)
	{
		path = ft_strjoin(paths[i], "/");
		cmdi = ft_strjoin(path, cmd);
		free(path);
		printf("cmdi = %s\n", cmdi);
		printf("access = %d, %d\n", access(cmdi, F_OK), access("/usr/bin/grep", F_OK));
		if (access(cmdi,F_OK) == 0)
		{
			ft_free_tab((void **)paths);
			return (cmdi);
		}
		i++;
	}
	return (NULL);
}