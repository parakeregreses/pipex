/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:01:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/15 15:05:43 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd1(int fd1[2], char *file1, char *command, char **envp, char **cmd_paths)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file1;

	pid = fork();
	if (pid == 0)
	{
		fd_file1 = open(file1, O_RDONLY);
		if (fd_file1 == -1)
			ft_perror_and_exit("cmd1");
		if (close(0) == -1)
			ft_perror_and_exit("close(0)");
		if (close(1) == -1)
			ft_perror_and_exit("close(1)");
		dup2(fd_file1, 0);
		dup2(fd1[OUT], 1);
		if (close(fd1[IN]) == -1)
			ft_perror_and_exit("close(fd1[IN])");	
		arguments = ft_split(command, ' ');
		execve(cmd_paths[0], arguments, envp);
		ft_perror_and_exit("execve 1:");
	}
	wait(NULL);
	if (close(fd1[OUT]) == -1)
		ft_perror_and_exit("close(fd1[OUT])");
}
