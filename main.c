/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:03:22 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/01/19 22:40:38 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

int	main(int argc, char **argv, char **envp)
{
	int		fd1[2];
	int		fd2[2];
	int		i;

	if (ft_parse(argc, argv) == 0)
		return (0);
	if (pipe(fd1) == -1)
		ft_perror_and_exit("pipe1 :");
	ft_cmd1(fd1, argv[1], argv[2], envp);
	printf("cmd1\n");
	i = 2;
	while (i < argc - 3)
	{
		if (i % 2== 0)
		{
			if (pipe(fd2) == -1)
				ft_perror_and_exit("pipe2 :");
			ft_cmd_even(fd1, fd2, argv[i + 1], envp);
			printf("cmd%i\n", i);
		}
		if (i % 2!= 0)
		{
			if (pipe(fd1) == -1)
				ft_perror_and_exit("pipe2 :");
			ft_cmd_even(fd1, fd2, argv[i + 1], envp);
			printf("cmd%i\n", i);
		}
		i++;
	}
	if (i % 2!= 0)
		ft_cmdn(fd1, argv[argc - 1], argv[argc - 2], envp);
	else
		ft_cmdn(fd2, argv[argc - 1], argv[argc - 2], envp);
	printf("cmdn\n");
	return (0);
}
