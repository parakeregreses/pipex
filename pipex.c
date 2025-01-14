/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:47:46 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/01/11 10:47:50 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	char	*strfile;
	char	*arguments[2];

	if (ft_parse(argc, argv) == 1)
		return (printf("file1 cmd1 cmd2 file2\n"));
	strfile = ft_filetostr(argv[1]);
	arguments[0] = strfile;
	arguments[1] = NULL;
	printf("%s\n", ft_strjoin("/usr/bin/", argv[2]));
	printf("excecve : \n");
	execve(ft_strjoin("/usr/bin/", argv[2]), arguments, NULL);
	perror(strerror(errno));
    printf("strfile = %s\n", strfile);
	free(strfile);
	return (0);
}
