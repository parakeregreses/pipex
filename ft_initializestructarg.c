/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_initializestructarg.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 15:59:51 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/16 15:59:55 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

t_arg	ft_initializestructarg(int argc, char **argv, char **envp, int here_doc)
{
	t_arg	arg;

	arg.argc = argc;
	arg.argv = argv;
	arg.envp = envp;
	arg.here_doc = here_doc;
	return (arg);
}
