/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd1heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:01:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/09 21:42:01 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd1heredoc(int fd1[2], t_arg arg, char **cmd_paths)
{
	pid_t	pid;
	char	**arguments;
	int		fd_temp;
	char	*name_temp;
	int		status;

	status = 0;
	name_temp = ft_tempfilename();
	fd_temp = create_tempfile(arg.argv[2], name_temp, cmd_paths);
	fd_temp = open(name_temp, O_RDONLY);
	pid = fork();
	if (pid == 0)
	{
		free(name_temp);
		if (fd_temp == -1 || close(0) == -1 || close(1) == -1
			|| dup2(fd_temp, 0) == -1 || dup2(fd1[OUT], 1) == -1
			|| close(fd1[IN]) == -1 || close(fd_temp) == -1)
			ft_perror_and_exit("", cmd_paths);
		arguments = ft_split(arg.argv[3], ' ');
		dprintf(2, "status = %d\n", status);
		execve(cmd_paths[0], arguments, arg.envp);
		ft_perror_and_exit("", cmd_paths);
	}
	wait(&status);
	dprintf(2, "pere status = %d\n", status);
	if (unlink(name_temp) == -1)
		ft_perror_and_exit("1", cmd_paths);
	if (close(fd1[OUT]) == -1)
		ft_perror_and_exit("2", cmd_paths);
	if (close(fd_temp) == -1)
		ft_perror_and_exit("3", cmd_paths);
	// if (status != 0)
	// 	ft_perror_and_exit("4", cmd_paths);
	free(name_temp);
}
