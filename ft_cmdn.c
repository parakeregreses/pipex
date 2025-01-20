/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmdn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:02:04 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/01/19 22:27:21 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

void	ft_cmdn(int fd[2], char *file2, char *cmd, char **envp)
{
	pid_t	pid;
	char	**arguments;
	char	*path;
	int		fd_file2;

	fd_file2 = open(file2, O_WRONLY);
	printf("n\n");
	pid = fork();
	if (pid == 0)
	{
		printf("hello\n");
		close(1);
		close(0);
		dup2(fd_file2, 1); //on "redirigie" la sortie standart dans notre file2. Maintenant, si on ecrit sur 1, on ecrit dans notre file2.
		dup2(fd[0], 0); //// si on lit depuis l'entree standart on lira en fait dans notre pipe1.
		close(fd[1]); // on ferme le pipe en ecriture pour lire dessus
		// close(fd1[0]);
		// close(fd_file2);
		arguments = ft_split(cmd, ' ');
		path = ft_strjoin("/usr/bin/", arguments[0]);
		printf("lancement execve n\n");
		execve(path, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1, donc dans file2.
		ft_perror_and_exit("execve n:");
	}
	wait(NULL);
	close(fd[0]);
}
