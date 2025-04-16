/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:48:00 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/14 19:11:32 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**ft_parse(t_arg arg, int here_doc)
{
	char	**commands;

	if (arg.argv == NULL || arg.argc < 5 + here_doc)
	{
		ft_printf("arguments should be such as file1 cmd1 cmd2 file2\n");
		return (NULL);
	}
	if (ft_isfile1(arg.argv[1], here_doc) == FALSE)
		return (NULL);
	commands = ft_parsecmd(arg, here_doc);
	return (commands);
}
