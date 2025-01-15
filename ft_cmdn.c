/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmdn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:02:04 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/01/15 18:02:10 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

void	ft_cmdn(int fd1[2], char *file2, char *cmd, char **envp)
{
	pid_t	pid;
	char	**arguments;
	char	*path;
	int		fd_file2;

	fd_file2 = open(file2, O_WRONLY);
	pid = fork();
	if (pid == 0)
	{
		close(1);
		dup2(fd_file2, 1); //on "redirigie" la sortie standart dans notre file2. Maintenant, si on ecrit sur 1, on ecrit dans notre file2.
		dup2(fd1[0], 0); //on lit depuis 0 pour lui depuis pipe.
		close(fd1[1]); // on ferme le pipe en ecriture pour lire dessus
		arguments = ft_split(cmd, ' ');
		path = ft_strjoin("/usr/bin/", arguments[0]);
		execve(path, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1, donc dans file2.
		ft_perror_and_exit("execve:");
	}
	wait(NULL);
	close(fd1[1]);
	close(fd1[0]);
}
