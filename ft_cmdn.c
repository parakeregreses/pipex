/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmdn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:02:04 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/28 13:12:25 by jlaine-b         ###   ########.fr       */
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

void	waiting(t_arg arg)
{
	int	i;
	int	status;

	i = 0;
	while (i++ < arg.argc - 3 - arg.hd)
		wait(&status);
}

void	ft_cmdn(int fd[2], t_arg arg, char *cmd_paths, char **cmd)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file2;

	fd_file2 = ft_initfile2(arg.argv[arg.argc - 1], arg.hd);
	pid = fork();
	if (pid == 0)
	{
		if (cmd_paths == NULL)
			free_and_exit_child(cmd, arg);
		if (fd_file2 == -1 || close(0) == -1 || close(1) == -1
			|| dup2(fd_file2, 1) == -1 || dup2(fd[IN], 0) == -1
			|| close(fd[IN]) == -1 || close(fd_file2) == -1)
			ft_perror_and_exit("", cmd, arg);
		arguments = ft_split(arg.argv[arg.argc - 2], ' ');
		if (arguments == NULL)
			ft_perror_and_exit("", cmd, arg);
		execve(cmd_paths, arguments, arg.envp);
		ft_perror_and_exit("", cmd, arg);
	}
	waiting(arg);
	if (close(fd[IN]) == -1 || close(fd_file2) == -1)
		ft_perror_and_exit("", cmd, arg);
}
