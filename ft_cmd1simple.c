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

	fd_file1 = open(arg.argv[1], O_RDONLY);
	pid = fork();
	if (pid == 0)
	{
		if (cmd_paths[0] == NULL)
			free_and_exit_child(cmd_paths, arg);
		if (close(0) == -1 || close(1) == -1
			|| dup2(fd_file1, 0) == -1 || dup2(pipe1[OUT], 1) == -1
			|| close(pipe1[OUT]) == -1 || close(pipe1[IN]) == -1
			|| close(fd_file1) == -1)
			ft_perror_and_exit("", cmd_paths, arg);
		arguments = ft_split(arg.argv[2], ' ');
		if (arguments == NULL)
			ft_perror_and_exit("", cmd_paths, arg);
		execve(cmd_paths[0], arguments, arg.envp);
		ft_perror_and_exit("", cmd_paths, arg);
	}
	close(fd_file1);
	if (close(pipe1[OUT]) == -1)
		ft_perror_and_exit("", cmd_paths, arg);
}
