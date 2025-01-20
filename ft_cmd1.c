/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:01:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/01/19 22:25:35 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

void	ft_cmd1(int fd1[2], char *file1, char *cmd, char **envp)
{
	pid_t	pid;
	char	**arguments;
	char	*path;
	int		fd_file1;

	pid = fork();
	if (pid == 0)
	{
		fd_file1 = open(file1, O_RDONLY);
		close(0);
		close(1);
		dup2(fd_file1, 0) ; // si on lit depuis l'entree standart on lira en fait dans notre fichier.
		dup2(fd1[1], 1); //on "redirigie" la sortie standart dans notre pipe. Maintenant, si on ecrit sur fd1 = 1, on ecrit dans notre pipe1.
		close(fd1[0]); // pas besoin de lire dans ce pipe, on écrit seulement dedans.
		// close(fd1[1]);
		// close(fd_file1);
		arguments = ft_split(cmd, ' ');
		path = ft_strjoin("/usr/bin/", arguments[0]);
		execve(path, arguments, envp); //execve lit depuis fd=0 (file1) et met son résultat dans fd=1 (pipe).
		ft_perror_and_exit("execve 1:");
	}
	wait(NULL);
	close(fd1[1]); // on ferme le fd sur lequel on a ecrit (pour lire dessus)
}
