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
			ft_perror_and_exit("cmd1");
		if (close(fd1[IN]) == -1)
			ft_perror_and_exit("close(fd1[IN])");
		arguments = ft_split(arg.argv[2], ' ');
		execve(cmd_paths[0], arguments, arg.envp);
		ft_perror_and_exit("execve 1:");
	}
	wait(NULL);
	char *line;
	close(fd1[OUT]);
	line = get_next_line(fd1[IN]);
	dprintf(2, "fd = %d, line = %s", fd1[IN], line);
	while (line != NULL)
	{
		line = get_next_line(fd1[IN]);
		dprintf(2, "%s", line);
	}
	// if (close(fd1[OUT]) == -1)
	// 	ft_perror_and_exit("close(fd1[OUT])");
}
