/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_iscmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 17:48:02 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/15 12:50:05 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*ft_findpathline(char **envp)
{
	int	i;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i]);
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
	paths = ft_split(pathline + 5, ':');
	return (paths);
}

char	*ft_iscmd(char *cmd, char **envp)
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
		free(simple_cmd);
		free(path);
		if (access(cmdi, F_OK) == 0)
		{
			free(cmdi);
			cmdi = ft_strdup(paths[i]);
			ft_free_tab((void **)paths);
			return (cmdi);
		}
		free(cmdi);
		i++;
	}
	ft_free_tab((void **)paths);
	ft_printf("command not found: %s", simple_cmd);
	return (NULL);
}
