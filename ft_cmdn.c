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

int	ft_initfile2(char *file2, int here_doc)
{
	int		fd_file2;

	ft_printf("%s\n", file2);
	if (here_doc == 1)
		fd_file2 = open(file2, O_WRONLY);
		// fd_file2 = open(file2, O_WRONLY | O_APPEND | O_RDWR | O_CREAT, 0666);
	else
		fd_file2 = open(file2, O_WRONLY);
		// fd_file2 = open(file2, O_WRONLY | O_TRUNC | O_RDWR | O_CREAT, 0666);
	return (fd_file2);
}

void	ft_cmdn(int fd[2], t_arg arg, char *cmd_paths, int here_doc)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file2;

	fd_file2 = ft_initfile2(arg.argv[arg.argc - 1], here_doc);
	printf("%d\n", fd_file2);
	if (fd_file2 == -1)
		ft_perror_and_exit("initcmdn");
	write(fd_file2, "ok", 2);
	pid = fork();
	if (pid == 0)
	{
		// if (close(fd[OUT]) == -1 || close(1) == -1)
		// 	printf("error\n");
		if (dup2(fd_file2, 1) == -1)
			ft_perror_and_exit("dup2cmdn");
		if (dup2(fd[IN], 0) == -1)
			ft_perror_and_exit("ifcmdn");
		arguments = ft_split(arg.argv[arg.argc - 2], ' ');
		execve(cmd_paths, arguments, arg.envp);
		ft_perror_and_exit("execve n:");
	}
	wait(NULL);
	if (close(fd[IN] == -1))
		ft_perror_and_exit("close(fd[IN])");
	if (here_doc == 1)
	{
		if (close(fd_file2) == -1)
			ft_perror_and_exit("close temp");
	}
}
