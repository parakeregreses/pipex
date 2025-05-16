/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmdn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:02:04 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/16 15:34:09 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_initfile2(char *file2, int here_doc)
{
	int		fd_file2;

	if (here_doc == 1)
		fd_file2 = open(file2, O_RDWR | O_APPEND | O_CREAT, 0666);
	else
		fd_file2 = open(file2, O_WRONLY | O_TRUNC | O_CREAT, 0666);
	return (fd_file2);
}

void	ft_cmdn(int fd[2], t_arg arg, char *cmd_paths, char **cmd)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file2;

	fd_file2 = ft_initfile2(arg.argv[arg.argc - 1], arg.hd);
	dprintf(2, "fdfile2 : %d\n", fd_file2);
	if (fd_file2 == -1)
		ft_perror_and_exit("", cmd);
	pid = fork();
	if (pid == 0)
	{
		if (close(0) == -1 || close(1) == -1
			|| dup2(fd_file2, 1) == -1)
			ft_perror_and_exit("", cmd);
		if (dup2(fd[IN], 0) == -1)
			ft_perror_and_exit("", cmd);
		arguments = ft_split(arg.argv[arg.argc - 2], ' ');
		dprintf(2, "pipe[in] = %d\n", fd[IN]);
		if (close(fd[IN]) == -1)
			ft_perror_and_exit("closefdincmdn\n", cmd);
		if (close(fd_file2) == -1)
			ft_perror_and_exit("", cmd);
		execve(cmd_paths, arguments, arg.envp);
		ft_perror_and_exit("", cmd);
	}
	dprintf(2, "fils2 : %d\n", pid);
	wait(NULL);
	if (close(fd[IN]) == -1)
		ft_perror_and_exit("", cmd);
	if (close(fd_file2) == -1)
		ft_perror_and_exit("", cmd);
}
