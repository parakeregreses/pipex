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
	int		fd_temp;
	char	*name_temp;

	name_temp = ft_tempfilename();
	pid = fork();
	if (pid == 0)
	{
		fd_temp = create_tempfile(arg.argv[2], name_temp);
		if (fd_temp == -1 || close(0) == -1 || close(1) == -1
			|| dup2(fd_temp, 0) == -1 || dup2(fd1[OUT], 1) == -1)
			ft_perror_and_exit("cmd1");
		if (close(fd1[IN]) == -1)
			ft_perror_and_exit("close(fd1[IN])");
		arguments = ft_split(arg.argv[3], ' ');
		dprintf(2, "cmd1hd path = %s, arg = %s\n", cmd_paths[0], arguments[0]);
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
	// if (unlink(name_temp) == -1)
	// 	ft_perror_and_exit("unlink");
	if (close(fd1[OUT]) == -1)
		ft_perror_and_exit("close(fd1[OUT])");
}
