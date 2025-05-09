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

void	ft_cmd1choice(int fd1[2], char ***cmd_paths_adr, t_arg arg)
{
	char	**cmd_paths;

	cmd_paths = *cmd_paths_adr;
	if (arg.hd == 0)
		ft_cmd1simple(fd1, arg, cmd_paths);
	else
		ft_cmd1heredoc(fd1, arg, cmd_paths);
	// char *line;
	// line = get_next_line(fd1[OUT]);
	// dprintf(2, "fd = %d, line = %s\n", fd1[OUT], line);
	// while (line != NULL)
	// {
	// 	line = get_next_line(fd1[OUT]);
	// 	dprintf(2, "%s\n", line);
	// }
	// close(fd1[IN]);
}

t_fds	ft_structfd(int fd1[2], int fd2[2])
{
	t_fds	fds;

	fds.fd1 = fd1;
	fds.fd2 = fd2;
	return (fds);
}

//we choose from which pipe we will read
// void	ft_cmdnchoice(t_fds fds, t_arg arg, char ***cmd, int i)
// {
// 	if (i % 2 == 0)
// 		ft_cmdn(fds.fd2, arg, (*cmd)[i - 1], arg.hd);
// 	else
// 		ft_cmdn(fds.fd2, arg, (*cmd)[i - 1], arg.hd);
// }

// i = cmd number
void	ft_pipex2(int fd1[2], char ***cmd, t_arg arg)
{
	int		fd2[2];
	int		i;
	t_fds	fds;

	dprintf(2, "%d\n", fd1[OUT]);
	i = 2;
	fds = ft_structfd(fd1, fd1);
	while (i < arg.argc - 3 - arg.hd)
	{
		dprintf(2, "boucle\n");
		if (i % 2 == 0)
		{
			if (pipe(fd2) == -1)
				ft_perror_and_exit("pipe");
			fds = ft_structfd(fd1, fd2);
			ft_cmd(fds, arg.argv[i + 1 + arg.hd], arg.envp, (*cmd)[i - 1]);
		}
		if (i % 2 != 0)
		{
			if (pipe(fd1) == -1)
				ft_perror_and_exit("pipe");
			fds = ft_structfd(fd2, fd1);
			ft_cmd(fds, arg.argv[i + 1 + arg.hd], arg.envp, (*cmd)[i - 1]);
		}
		i++;
	}
	ft_cmdn(fds.fd2, arg, (*cmd)[i - 1], arg.hd);
}

void	ft_pipex(char ***cmd_paths_adr, t_arg arg)
{
	int		fd1[2];

	dprintf(2, "%d\n", fd1[OUT]);
	if (pipe(fd1) == -1)
		ft_perror_and_exit("pipe1");
	dprintf(2, "%d\n", fd1[OUT]);
	ft_cmd1choice(fd1, cmd_paths_adr, arg);
	ft_pipex2(fd1, cmd_paths_adr, arg);
}
