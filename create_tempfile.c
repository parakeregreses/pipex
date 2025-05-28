/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_tempfile.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 09:36:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/09 20:53:53 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/pipex.h"

char	*ft_tempfilename(void)
{
	char	*tempfilename;
	char	*un;

	tempfilename = ft_strdup("tempfile");
	while (access(tempfilename, F_OK) == 0)
	{
		un = ft_strdup("1");
		tempfilename = ft_strjoinfree(tempfilename, un);
	}
	return (tempfilename);
}

int	create_tempfile(char *lim, char *name_file1, char **cmd_paths, t_arg arg)
{
	char	*line;
	int		fd_tempfile;
	char	*lim_return;

	fd_tempfile = open(name_file1, O_RDWR | O_CREAT, 00777);
	if (fd_tempfile == -1)
	{
		free(name_file1);
		ft_perror_and_exit("", cmd_paths, arg);
	}
	lim_return = ft_strjoin(lim, "\n");
	line = get_next_line(1);
	while (ft_strcmp(line, lim_return) != 0)
	{
		write(fd_tempfile, line, ft_strlen(line));
		free(line);
		line = get_next_line(1);
	}
	free(lim_return);
	free(line);
	close(fd_tempfile);
	return (fd_tempfile);
}
