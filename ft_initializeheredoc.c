/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_initializeheredoc.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:32:30 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/14 20:35:06 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_initializeheredoc(char *firstarg)
{
	int	here_doc;

	here_doc = 0;
	if (ft_strcmp(firstarg, "here_doc") == 0)
		here_doc = 1;
	return (here_doc);
}
