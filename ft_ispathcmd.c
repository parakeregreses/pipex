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
char	**ft_splitpaths(char **envp)
{
	char	*pathline;
	char	**paths;

	pathline = ft_findpathline(envp);
	if (pathline == NULL)
		return (NULL);
	paths = ft_split(pathline, ':');
	return (paths);
}

char *ft_ispathcmd(char *cmd, char **envp)
{
	char	**paths;
	char	*path;
	char	*cmdi;
	char	*simple_cmd;
	int		i;

	i = 0;
	paths = ft_splitpaths(envp);
	while (paths[i] != NULL)
	{
		path = ft_strjoin(paths[i], "/");
		simple_cmd = ft_firstword(cmd, ' ');
		cmdi = ft_strjoin(path, simple_cmd);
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