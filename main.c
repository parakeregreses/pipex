/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:03:22 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/28 13:12:54 by jlaine-b         ###   ########.fr       */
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
		ft_free_tab_full((void *)cmd_paths, arg.argc - 3 - arg.hd);
	return (0);
}
