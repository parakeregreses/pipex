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

void	ft_cmd(t_fds fds, char *cmd, char **envp, char *cmd_paths)
{
	pid_t	pid;
	char	**arguments;

	pid = fork();
	if (pid == 0)
	{
		if (close(0) == -1 || close(1) == -1
			|| dup2(fds.fd1[IN], 0) == -1 || dup2(fds.fd2[OUT], 1) == -1)
			ft_perror_and_exit("cmd");
		if (close(fds.fd2[IN]) == -1)
			ft_perror_and_exit("close fd2[IN]");
		arguments = ft_split(cmd, ' ');
		execve(cmd_paths, arguments, envp);
		ft_perror_and_exit("execve even:");
	}
	wait(NULL);
	if (close(fds.fd2[OUT]) == -1)
		ft_perror_and_exit("close fd2[OUT]");
}
