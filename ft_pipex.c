/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pipex.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 13:01:43 by jlaineb           #+#    #+#             */
/*   Updated: 2025/05/09 21:42:56 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd1choice(int pipe1[2], char ***cmd_paths_adr, t_arg arg)
{
	char	**cmd_paths;

	cmd_paths = *cmd_paths_adr;
	if (arg.hd == 0)
		ft_cmd1simple(pipe1, arg, cmd_paths);
	else
		ft_cmd1heredoc(pipe1, arg, cmd_paths);
	close(pipe1[OUT]);
}

t_fds	ft_structfd(int fd1[2], int fd2[2])
{
	t_fds	fds;

	fds.fd1 = fd1;
	fds.fd2 = fd2;
	return (fds);
}

// i = cmd number
void	ft_pipex2(int fd1[2], char ***cmd, t_arg arg)
{
	int		fd2[2];
	int		i;
	t_fds	fds;

	i = 2;
	fds = ft_structfd(fd1, fd1);
	while (i < arg.argc - 3 - arg.hd)
	{
		if (i % 2 == 0)
		{
			if (pipe(fd2) == -1)
				ft_perror_and_exit("", *cmd);
			fds = ft_structfd(fd1, fd2);
			ft_cmd(fds, arg, *cmd, i);
		}
		if (i % 2 != 0)
		{
			if (pipe(fd1) == -1)
				ft_perror_and_exit("", *cmd);
			fds = ft_structfd(fd2, fd1);
			ft_cmd(fds, arg, *cmd, i);
		}
		i++;
	}
	ft_cmdn(fds.fd2, arg, (*cmd)[i - 1], *cmd);
	if (i > 2)
	{
		close(fds.fd1[IN]);
		close(fds.fd1[OUT]);
	}
}

void	ft_pipex(char ***cmd_paths_adr, t_arg arg)
{
	int		pipe1[2];

	if (pipe(pipe1) == -1)
		ft_perror_and_exit("", *cmd_paths_adr);
	ft_cmd1choice(pipe1, cmd_paths_adr, arg);
	ft_pipex2(pipe1, cmd_paths_adr, arg);
}
