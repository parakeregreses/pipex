/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:52:25 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/15 17:41:01 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd(t_fds fds, t_arg arg, char **cmd_paths, int i)
{
	pid_t	pid;
	char	**arguments;
	// int		status;

	pid = fork();
	if (pid == 0)
	{
		if (cmd_paths[i - 1] == NULL)
			ft_perror_and_exit("", NULL);
		if (dup2(fds.fd1[IN], 0) == -1 || dup2(fds.fd2[OUT], 1) == -1
			|| close(fds.fd2[IN]) == -1 || close(fds.fd1[IN]) == -1
			|| close(fds.fd2[OUT]) == -1)
			ft_perror_and_exit("", cmd_paths);
		arguments = ft_split(arg.argv[i + 1 + arg.hd], ' ');
		if (arguments == NULL)
			ft_perror_and_exit("", cmd_paths);
		execve(cmd_paths[i - 1], arguments, arg.envp);
		ft_perror_and_exit("", cmd_paths);
	}
	// wait(&status);
	if (close(fds.fd2[OUT]) == -1 || close(fds.fd1[IN]) == -1)
		ft_perror_and_exit("", cmd_paths);
}
