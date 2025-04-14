/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd_even.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:52:25 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/14 19:52:26 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd_even(int fd1[2], int fd2[2], char *cmd, char **envp)
{
	pid_t	pid;
	char	**arguments;
	char	*path;

	// printf("cmdi = %s\n", cmd);
	pid = fork();
	if (pid == 0)
	{
		close(0);
		close(1);
		dup2(fd1[0], 0); // si on lit depuis l'entree standart on lira en fait dans notre pipe1.
		dup2(fd2[1], 1); //on "redirigie" la sortie standart dans notre pipe2. Maintenant, si on ecrit sur fd1 = 1, on ecrit dans notre pipe2.
		if (close(fd2[0]) == -1)
			ft_perror_and_exit("close fd2[0]");
		if (close(fd1[0]) == -1)
			ft_perror_and_exit("close fd1[0]");
		// close(fd1[0]);
		close(fd1[1]); // on ferme pipe 1 en ecriture pour lire dessus
		arguments = ft_split(cmd, ' ');
		path = ft_strjoin("/usr/bin/", arguments[0]);
		(void) envp;
		execve(path, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1 (pipe2).
		ft_perror_and_exit("execve even:");
	}
	wait(NULL);
	close(fd2[1]);
}
