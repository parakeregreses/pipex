/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmdn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:02:04 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/15 19:18:47 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

void	ft_cmdn(int fd[2], char *file2, char *cmd, char **envp, char *cmd_paths, int here_doc)
{
	pid_t	pid;
	char	**arguments;
	int		fd_file2;

	pid = fork();
	if (pid == 0)
	{
		if (here_doc == 1)
			fd_file2 = open(file2, O_WRONLY | O_APPEND | O_CREAT,  0666);
		else
			fd_file2 = open(file2, O_WRONLY | O_TRUNC | O_CREAT,  0666);
		if (fd_file2 == -1)
		{
			ft_printf("unable to open %s\n", file2);
			return ;
		}
		close(1);
		close(0);
		dup2(fd_file2, 1); //on "redirigie" la sortie standart dans notre file2. Maintenant, si on ecrit sur 1, on ecrit dans notre file2.
		dup2(fd[0], 0); //// si on lit depuis l'entree standart on lira en fait dans notre pipe1.
		// close(fd[1]); // on ferme le pipe en ecriture pour lire dessus
		// close(fd1[0]);
		// close(fd_file2);
		arguments = ft_split(cmd, ' ');
		execve(cmd_paths, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1, donc dans file2.
		ft_perror_and_exit("execve n:");
	}
	wait(NULL);
	close(fd[0]);
}
