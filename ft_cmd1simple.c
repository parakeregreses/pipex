/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd1simple.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:01:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/16 15:32:27 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd1simple(int pipe1[2], t_arg arg, char **cmd_paths)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file1;
	int		status;

	status = 0;
	fd_file1 = open(arg.argv[1], O_RDONLY);
	pid = fork();
	if (pid == 0)
	{
		if (fd_file1 == -1 || close(0) == -1 || close(1) == -1
			|| dup2(fd_file1, 0) == -1 || dup2(pipe1[OUT], 1) == -1
			|| close(pipe1[OUT]) == -1 || close(pipe1[IN]) == -1
			|| close(fd_file1) == -1)
			ft_perror_and_exit("", cmd_paths);
		arguments = ft_split(arg.argv[2], ' ');
		if (arguments == NULL)
			ft_perror_and_exit("", cmd_paths);
		dprintf(2, "oh yes !\n");
		execve(cmd_paths[0], arguments, arg.envp);
		dprintf(2, "oh no !\n");
		ft_perror_and_exit("", cmd_paths);
	}
	wait(&status);
	if (close(pipe1[OUT]) == -1 || close(fd_file1) == -1 || status != 0)
		ft_perror_and_exit("", cmd_paths);
}
