/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:03:22 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/09 21:45:16 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

//cmd_paths: paths of the executable of the commands,
//including the executable names
int	main(int argc, char **argv, char **envp)
{
	int		here_doc;
	char	**cmd_paths;
	t_arg	arg;

	here_doc = ft_initializeheredoc(argv[1]);
	arg = ft_initializestructarg(argc, argv, envp, here_doc);
	cmd_paths = ft_parse(arg);
	if (cmd_paths == NULL)
		return (0);
	ft_pipex(&cmd_paths, arg);
	if (cmd_paths != NULL)
		ft_free_tab((void *)cmd_paths);
	return (0);
}
