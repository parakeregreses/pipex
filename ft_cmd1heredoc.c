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

void	ft_cmd1heredoc(int fd1[2], t_arg arg, char **cmd_paths)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file1;
	char	*name_file1;

	name_file1 = ft_tempfile();
	pid = fork();
	printf("cmd1heredoc\n");
	if (pid == 0)
	{
		fd_file1 = ft_heredoc(arg.argv[2], name_file1);
		if (fd_file1 == -1 || close(0) == -1 || close(1) == -1
			|| dup2(fd_file1, 0) == -1 || dup2(fd1[OUT], 1) == -1)
			ft_perror_and_exit("cmd1");
		if (close(fd1[IN]) == -1)
			ft_perror_and_exit("close(fd1[IN])");
		arguments = ft_split(arg.argv[3], ' ');
		dprintf(2, "cmdpath = %s\n", cmd_paths[0]);
		execve(cmd_paths[0], arguments, arg.envp);
		ft_perror_and_exit("execve 1:");
	}
	wait(NULL);
	// if (unlink(name_file1) == -1)
		// ft_perror_and_exit("unlink");
	if (close(fd1[OUT]) == -1)
		ft_perror_and_exit("close(fd1[OUT])");
}
