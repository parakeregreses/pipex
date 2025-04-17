/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 09:36:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/16 09:36:30 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/pipex.h"

char	*ft_tempfile(void)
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

int	ft_heredoc(char *limiter, char *name_file1)
{
	char	*line;
	int		fd_tempfile;
	int		i;

	i = 0;
	name_file1 = ft_tempfile();
	fd_tempfile = open(name_file1, O_RDWR | O_CREAT, 0666);
	if (fd_tempfile == -1)
		ft_perror_and_exit("cmd1");
	line = get_next_line(1);
	while (ft_strcmp(line, ft_strjoin(limiter, "\n")) != 0)
	{
		write(fd_tempfile, line, ft_strlen(line));
		line = get_next_line(1);
	}
	return (fd_tempfile);
}
