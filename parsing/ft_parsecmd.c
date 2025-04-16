/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsecmd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:46:05 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/15 12:35:43 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**ft_parsecmd(t_arg arg, int here_doc)
{
	int		i;
	int		n_command;
	char	**commands;

	n_command = arg.argc - 3 - here_doc;
	commands = malloc(sizeof(char *) * (n_command + 1));
	if (!commands)
		return (NULL);
	i = 2 + here_doc;
	while (i < arg.argc - 1)
	{
		commands[i - 2 - here_doc] = ft_iscmd(arg.argv[i], arg.envp);
		if (commands[i - 2 - here_doc] == NULL)
		{
			ft_free_tab((void **)commands);
			return (NULL);
		}
		i++;
	}
	return (commands);
}
