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

void	ft_cmd1(int fd1[2], char ***cmd_paths_adr, int here_doc, t_arg arg)
{
	char	**cmd_paths;

	cmd_paths = *cmd_paths_adr;
	if (here_doc == 0)
		ft_cmd1simple(fd1, arg, cmd_paths);
	else
		ft_cmd1heredoc(fd1, arg, cmd_paths);
}

void	ft_pipex2(int fd1[2], char ***cmd_paths_adr, int here_doc, t_arg arg)
{
	int		fd2[2];
	int		i;
	char	**cmd_paths;

	cmd_paths = *cmd_paths_adr;
	i = 2;
	while (i < arg.argc - 3)
	{
		if (i % 2 == 0)
		{
			if (pipe(fd2) == -1)
				ft_perror_and_exit("pipe");
			ft_cmd(fd1, fd2, arg.argv[i + 1 + here_doc], arg.envp, cmd_paths[i - 1]);
		}
		if (i % 2 != 0)
		{
			if (pipe(fd1) == -1)
				ft_perror_and_exit("pipe");
			ft_cmd(fd2, fd1, arg.argv[i + 1 + here_doc], arg.envp, cmd_paths[i - 1]);
		}
		i++;
	}
	if (i % 2 == 0)
		ft_cmdn(fd1, arg.argv[arg.argc - 1], arg.argv[arg.argc - 2], arg.envp, cmd_paths[i - 1], here_doc);
	else
		ft_cmdn(fd2, arg.argv[arg.argc - 1], arg.argv[arg.argc - 2], arg.envp, cmd_paths[i - 1], here_doc);
}

void	ft_pipex(char ***cmd_paths_adr, int here_doc, t_arg arg)
{
	int		fd1[2];
	// int		fd2[2];
	// int		i;
	// char	**cmd_paths;

	// cmd_paths = *cmd_paths_adr;
	if (pipe(fd1) == -1)
		ft_perror_and_exit("pipe1");
	ft_cmd1(fd1, cmd_paths_adr, here_doc, arg);
	ft_pipex2(fd1, cmd_paths_adr, here_doc, arg);
	// i = 2;
	// while (i < arg.argc - 3)
	// {
	// 	if (i % 2 == 0)
	// 	{
	// 		if (pipe(fd2) == -1)
	// 			ft_perror_and_exit("pipe2 :");
	// 		ft_cmd(fd1, fd2, arg.argv[i + 1 + here_doc], arg.envp, cmd_paths[i - 1]);
	// 	}
	// 	if (i % 2 != 0)
	// 	{
	// 		if (pipe(fd1) == -1)
	// 			ft_perror_and_exit("pipe2 :");
	// 		ft_cmd(fd2, fd1, arg.argv[i + 1 + here_doc], arg.envp, cmd_paths[i - 1]);
	// 	}
	// 	i++;
	// }
	// if (i % 2 == 0)
	// 	ft_cmdn(fd1, arg.argv[arg.argc - 1], arg.argv[arg.argc - 2], arg.envp, cmd_paths[i - 1], here_doc);
	// else
	// 	ft_cmdn(fd2, arg.argv[arg.argc - 1], arg.argv[arg.argc - 2], arg.envp, cmd_paths[i - 1], here_doc);
}
