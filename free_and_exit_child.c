/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_and_exit_child.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 13:07:47 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/28 13:07:53 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_and_exit_child(char **cmd_paths, t_arg arg)
{
	ft_free_tab_full((void **)cmd_paths, arg.argc - 3 - arg.hd);
	exit(EXIT_SUCCESS);
}
