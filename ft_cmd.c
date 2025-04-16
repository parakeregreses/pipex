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

void	ft_cmd(int fd1[2], int fd2[2], char *cmd, char **envp, char *cmd_paths)
{
	pid_t	pid;
	char	**arguments;

	pid = fork();
	if (pid == 0)
	{
		if (close(0) == -1 || close(1) == -1 || 
			dup2(fd1[IN], 0) == -1 || dup2(fd2[OUT], 1) == -1)
			ft_perror_and_exit("cmd");
		if (close(fd2[IN]) == -1)
			ft_perror_and_exit("close fd2[IN]");
		arguments = ft_split(cmd, ' ');
		dprintf(2, "cmd path : %s, arg1 : %s\n", cmd_paths, arguments[0]);
		execve(cmd_paths, arguments, envp);
		ft_perror_and_exit("execve even:");
	}
	wait(NULL);
	if (close(fd2[OUT]) == -1)
		ft_perror_and_exit("close fd2[OUT]");
}
