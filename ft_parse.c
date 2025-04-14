/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:48:00 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/14 17:47:42 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**ft_parse(int argc, char **argv, int here_doc, char **envp)
{
	char	**commands;

	if (argv == NULL || argc < 5 + here_doc)
	{
		ft_printf("arguments should be such as file1 cmd1 cmd2 file2\n");
		return (NULL);
	}
	if (ft_isfile1(argv, here_doc) == FALSE)
	{
		ft_printf("%s: No such file or directory", argv[1]);
		return (NULL);
	}
	commands = ft_parse_cmd(argc, argv, here_doc, envp);
	return (commands);
}
