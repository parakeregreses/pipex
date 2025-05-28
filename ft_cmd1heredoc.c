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

void	free_and_exit(char **cmd_paths, t_arg arg)
{
	ft_free_tab_full((void **)cmd_paths, arg.argc - 3 - arg.hd);
	exit(EXIT_SUCCESS);
}

void	ft_cmd1heredoc(int fd1[2], t_arg arg, char **cmd_paths)
{
	pid_t	pid;
	char	**arguments;
	int		fd_temp;
	char	*name_temp;

	name_temp = ft_tempfilename();
	fd_temp = create_tempfile(arg.argv[2], name_temp, cmd_paths, arg);
	fd_temp = open(name_temp, O_RDONLY);
	pid = fork();
	if (pid == 0)
	{
		free(name_temp);
		if (cmd_paths[0] == NULL)
			free_and_exit(cmd_paths, arg);
		if (fd_temp == -1 || dup2(fd_temp, 0) == -1 || dup2(fd1[OUT], 1) == -1
			|| close(fd1[IN]) == -1 || close(fd_temp) == -1)
			ft_perror_and_exit("", cmd_paths, arg);
		arguments = ft_split(arg.argv[3], ' ');
		execve(cmd_paths[0], arguments, arg.envp);
		ft_perror_and_exit("", cmd_paths, arg);
	}
	if (unlink(name_temp) == -1 || close(fd1[OUT]) == -1
		|| close(fd_temp) == -1)
		ft_perror_and_exit("", cmd_paths, arg);
	free(name_temp);
}
