/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isfile1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:46:23 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/14 19:49:45 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_isfile1(char *file1, int here_doc)
{
	if (here_doc == TRUE)
		return (TRUE);
	if (access(file1, F_OK | R_OK) != 0)
	{
		perror(file1);
		return (FALSE);
	}
	return (TRUE);
}
