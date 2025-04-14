/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isfile2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:48:19 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/14 19:49:55 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_isfile2(int argc, char **argv)
{
	if (access(argv[argc - 1], F_OK | W_OK | R_OK) == 0)
		return (TRUE);
	return (FALSE);
}
