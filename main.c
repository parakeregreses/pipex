/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:03:22 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/01/15 18:03:29 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

int	main(int argc, char **argv, char **envp)
{
	int		fd1[2];
	// int		fd2[2];
	// int		i;

	if (ft_parse(argc, argv) == 0)
		return (0);
	if (pipe(fd1) == -1)
		ft_perror_and_exit("pipe :");
	ft_cmd1(fd1, argv[1], argv[2], envp);
	// i = 0;
	// while (i < argc - 5)
	// {
	// 	if (i % 2== 0)
	// 	{
	// 		if (pipe(fd2) == -1)
	// 			ft_perror_and_exit("pipe :");
	// 		ft_cmd_even(fd1, fd2, argc, argv, envp);
	// 	}
	// }
	ft_cmdn(fd1, argv[argc - 1], argv[argc - 2], envp);
	close(fd1[0]);
	return (0);
}
