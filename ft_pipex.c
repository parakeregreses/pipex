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

void	ft_cmd1(int fd1[2], char ***cmd_paths_adr, t_arg arg)
{
	char	**cmd_paths;

	cmd_paths = *cmd_paths_adr;
	if (arg.here_doc == 0)
		ft_cmd1simple(fd1, arg, cmd_paths);
	else
		ft_cmd1heredoc(fd1, arg, cmd_paths);
}

t_fds	ft_structfd(int fd1[2],int fd2[2])
{
	t_fds	fds;

	fds.fd1 = fd1;
	fds.fd2 = fd2;
	return (fds);
}

void	ft_cmdnchoice(t_fds fds, t_arg arg, char ***cmd, int i)
{
	if (i % 2 == 0)
		ft_cmdn(fds.fd1, arg.argv[arg.argc - 1], arg.argv[arg.argc - 2], arg.envp, (*cmd)[i - 1], arg.here_doc);
	else
		ft_cmdn(fds.fd2, arg.argv[arg.argc - 1], arg.argv[arg.argc - 2], arg.envp, (*cmd)[i - 1], arg.here_doc);
}
void	ft_pipex2(int fd1[2], char ***cmd, t_arg arg)
{
	int		fd2[2];
	int		i;
	t_fds	fds;

	i = 2;
	while (i < arg.argc - 3)
	{
		if (i % 2 == 0)
		{
			if (pipe(fd2) == -1)
				ft_perror_and_exit("pipe");
			fds = ft_structfd(fd1, fd2);
			ft_cmd(fds, arg.argv[i + 1 + arg.here_doc], arg.envp, (*cmd)[i - 1]);
		}
		if (i % 2 != 0)
		{
			if (pipe(fd1) == -1)
				ft_perror_and_exit("pipe");
			fds = ft_structfd(fd2, fd1);
			ft_cmd(fds, arg.argv[i + 1 + arg.here_doc], arg.envp, (*cmd)[i - 1]);
		}
		i++;
	}
	ft_cmdnchoice(fds, arg, cmd, i);
}

void	ft_pipex(char ***cmd_paths_adr, t_arg arg)
{
	int		fd1[2];

	if (pipe(fd1) == -1)
		ft_perror_and_exit("pipe1");
	ft_cmd1(fd1, cmd_paths_adr, arg);
	ft_pipex2(fd1, cmd_paths_adr, arg);
}
