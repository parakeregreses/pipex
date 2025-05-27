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

int	narguments(t_arg arg)
{
	if (arg.argv == NULL || arg.argc < 5 + arg.hd)
	{
		ft_printf("arguments should be such as file1 cmd1 cmd2 file2\n");
		return (1);
	}
	return (0);
}

int	checkfile1(t_arg arg, int error)
{
	if (ft_isfile1(arg.argv[1], arg.hd) == FALSE)
		error++;
	return (error);
}

char	**ft_parse(t_arg arg)
{
	char	**commands;
	int		error;
	int		i;

	error = narguments(arg);
	error = checkfile1(arg, error);
	commands = ft_calloc(sizeof(char *), (arg.argc - 2 - arg.hd));
	if (!commands)
		return (NULL);
	i = 2 + arg.hd;
	while (i < arg.argc - 1)
	{
		commands[i - 2 - arg.hd] = ft_iscmd(arg.argv[i], arg.envp);
		if (commands[i - 2 - arg.hd] == NULL)
			error++;
		i++;
	}
	if (error == 0)
		return (commands);
	ft_free_tab_full((void *)commands, arg.argc - 2 - arg.hd);
	return (NULL);
}
