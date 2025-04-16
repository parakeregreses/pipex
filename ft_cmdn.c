/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmdn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:02:04 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/15 19:18:47 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

void	ft_cmdn(int fd[2], char *file2, char *cmd, char **envp, char *cmd_paths, int here_doc)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file2;

	pid = fork();
	if (pid == 0)
	{
		if (here_doc == 1)
			fd_file2 = open(file2, O_WRONLY | O_APPEND | O_CREAT, 0666);
		else
			fd_file2 = open(file2, O_WRONLY | O_TRUNC | O_CREAT, 0666);
		if (fd_file2 == -1)
			ft_perror_and_exit("cmdn");
		if (close(0) == -1)
			ft_perror_and_exit("close(0)");
		if (close(1) == -1)
			ft_perror_and_exit("close(1)");
		dup2(fd_file2, 1);
		dup2(fd[IN], 0);
		arguments = ft_split(cmd, ' ');
		execve(cmd_paths, arguments, envp);
		ft_perror_and_exit("execve n:");
	}
	wait(NULL);
	if (close(fd[IN] == -1))
		ft_perror_and_exit("close(fd[IN])");
}
