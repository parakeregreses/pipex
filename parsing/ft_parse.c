/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:48:00 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/28 13:12:57 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	narguments(t_arg arg)
{
	if (arg.argv == NULL || arg.argc < 5 + arg.hd)
	{
		ft_printf("arguments should be such as file1 cmd1 cmd2 file2\n");
		exit(EXIT_FAILURE);
	}
}

int	checkfile1(t_arg arg)
{
	if (ft_isfile1(arg.argv[1], arg.hd) == FALSE)
		return (1);
	return (0);
}

char	**ft_parse(t_arg arg)
{
	char	**commands;
	int		f1;
	int		i;

	narguments(arg);
	f1 = checkfile1(arg);
	commands = ft_calloc(sizeof(char *), (arg.argc - 2 - arg.hd));
	if (!commands)
		return (NULL);
	if (f1 == 1)
		commands[0] = NULL;
	i = 2 + arg.hd + f1;
	while (i < arg.argc - 1)
	{
		commands[i - 2 - arg.hd] = ft_iscmd(arg.argv[i], arg.envp);
		i++;
	}
	return (commands);
}
