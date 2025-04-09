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

int	ft_parse(int argc, char **argv, int here_doc, char **envp)
{
	if (argv == NULL || argc < 5 + here_doc)
		return (FALSE);
	if (ft_isfile1(argv, here_doc) == FALSE)
		return (FALSE);
	if (ft_isfile2(argc, argv) == FALSE)
		return (FALSE);
	if (ft_parse_cmd(argc, argv, here_doc, envp) == FALSE)
	return (TRUE);
}
