/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pipex.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 13:01:43 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/15 19:38:29 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_pipex(char ***cmd_paths_adr, int here_doc, int argc, char **argv, char **envp)
{
	int		fd1[2];
	int		fd2[2];
	int		i;
	char	**cmd_paths;

	cmd_paths = *cmd_paths_adr;

	if (pipe(fd1) == -1)
		ft_perror_and_exit("pipe1");
	if (here_doc == 0)
		ft_cmd1(fd1, argv[1], argv[2], envp, cmd_paths);
	else
		return ;//ft_cmd1heredoc(fd1, argv[1], argv[2], envp, cmd_paths);
	i = 2;
	while (i < argc - 3)
	{
		if (i % 2 == 0)
		{
			if (pipe(fd2) == -1)
				ft_perror_and_exit("pipe2 :");
			ft_cmd(fd1, fd2, argv[i + 1 + here_doc], envp, cmd_paths[i - 1]);
		}
		if (i % 2 != 0)
		{
			if (pipe(fd1) == -1)
				ft_perror_and_exit("pipe2 :");
			ft_cmd(fd2, fd1, argv[i + 1 + here_doc], envp, cmd_paths[i - 1]);
		}
		i++;
	}
	if (i % 2 == 0)
		ft_cmdn(fd1, argv[argc - 1], argv[argc - 2], envp, cmd_paths[i - 1], here_doc);
	else
		ft_cmdn(fd2, argv[argc - 1], argv[argc - 2], envp, cmd_paths[i - 1], here_doc);
}