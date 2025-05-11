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

			// ft_cmd(fds, arg, *cmd, i);
			// ft_cmd(fds, arg.argv[i + 1 + arg.hd], arg.envp, (cmd)[i - 1]);
// void	ft_cmd(t_fds fds, char *cmd, char **envp, char *cmd_paths);
void	ft_cmd(t_fds fds, t_arg arg, char **cmd_paths, int i)
{
	pid_t	pid;
	char	**arguments;

	pid = fork();
	if (pid == 0)
	{
		if (close(0) == -1 || close(1) == -1
			|| dup2(fds.fd1[IN], 0) == -1 || dup2(fds.fd2[OUT], 1) == -1)
			ft_perror_and_exit("", cmd_paths);
		if (close(fds.fd2[IN]) == -1)
			ft_perror_and_exit("", cmd_paths);
		arguments = ft_split(arg.argv[i + 1 + arg.hd], ' ');
		execve(cmd_paths[i - 1], arguments, arg.envp);
		ft_perror_and_exit("", cmd_paths);
	}
	wait(NULL);
	if (close(fds.fd2[OUT]) == -1)
		ft_perror_and_exit("", cmd_paths);
}
