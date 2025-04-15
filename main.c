/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:03:22 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/15 17:41:38 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

int	main(int argc, char **argv, char **envp)
{
	int		here_doc;
	char	**cmd_paths;

	here_doc = ft_initializeheredoc(argv[1]);
	cmd_paths = ft_parse(argc, argv, here_doc, envp);
	if (cmd_paths == NULL)
		return (0);
	ft_pipex(&cmd_paths, here_doc, argc, argv, envp);
	ft_free_tab((void *)cmd_paths);
	return (0);
}
