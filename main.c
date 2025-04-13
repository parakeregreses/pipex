/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:03:22 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/13 20:55:29 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

int	main(int argc, char **argv, char **envp)
{
	int		fd1[2];
	int		fd2[2];
	int		i;
	int		here_doc;
	char	**cmd;

	here_doc = 0;
	if (ft_strcmp(argv[1],"here_doc") == 0)
		here_doc = 1;
	// printf("here_doc = %d\n", here_doc);
	cmd = ft_parse(argc, argv, here_doc, envp);
	if (cmd == NULL)
	{
		printf("main wrong parse\n");
		return (0);
	}
	printf("correct parse\n");
	return (0);
	if (pipe(fd1) == -1)
		ft_perror_and_exit("pipe1");
	ft_cmd1(fd1, argv[1], argv[2], envp);
	// printf("cmd1\n");
	i = 2;
	while (i < argc - 3)
	{
		if (i % 2== 0)
		{
			if (pipe(fd2) == -1)
				ft_perror_and_exit("pipe2 :");
			ft_cmd_even(fd1, fd2, argv[i + 1], envp);
			// printf("cmd%i\n", i);
		}
		if (i % 2!= 0)
		{
			if (pipe(fd1) == -1)
				ft_perror_and_exit("pipe2 :");
			dprintf(2, "piped");
			ft_cmd_even(fd2, fd1, argv[i + 1], envp);
			// printf("cmd%i\n", i);
		}
		i++;
	}
	if (i % 2== 0)
		ft_cmdn(fd1, argv[argc - 1], argv[argc - 2], envp);
	else
		ft_cmdn(fd2, argv[argc - 1], argv[argc - 2], envp);
	// printf("cmdn\n");
	return (0);
}
