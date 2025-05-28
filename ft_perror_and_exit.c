/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_perror_and_exit.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:50:25 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/14 19:50:36 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_perror_and_exit(char *error, char **tab, t_arg arg)
{
	ft_free_tab_full((void *)tab, arg.argc - 3 - arg.hd);
	perror(error);
	exit(EXIT_FAILURE);
}
