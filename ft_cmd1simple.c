/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd1simple.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:01:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/09 21:42:20 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd1simple(int fd1[2], t_arg arg, char **cmd_paths)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file1;

	pid = fork();
	if (pid == 0)
	{
		fd_file1 = open(arg.argv[1], O_RDONLY);
		if (fd_file1 == -1 || close(0) == -1 || close(1) == -1
			|| dup2(fd_file1, 0) == -1 || dup2(fd1[OUT], 1) == -1)
			ft_perror_and_exit("", cmd_paths);
		if (close(fd1[IN]) == -1)
			ft_perror_and_exit("", cmd_paths);
		arguments = ft_split(arg.argv[2], ' ');
		execve(cmd_paths[0], arguments, arg.envp);
		ft_perror_and_exit("", cmd_paths);
	}
	wait(NULL);
	if (close(fd1[OUT]) == -1)
		ft_perror_and_exit("", cmd_paths);
}
