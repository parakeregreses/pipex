/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:48:00 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/02 19:21:22 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_parse(int argc, char **argv, int here_doc)
{
	if (argc >= 5 + here_doc || argv != NULL)
	{
		if (access(argv[1],F_OK|R_OK) == 0)
		{
			if (access(argv[argc - 1],F_OK|W_OK|R_OK)==0)
				return (1);
		}
	}
	// printf("wrong parse\n");
	return (0);
}
