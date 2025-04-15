/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:52:25 by jlaineb           #+#    #+#             */
/*   Updated: 2025/04/15 17:41:01 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_cmd(int fd1[2], int fd2[2], char *cmd, char **envp, char *cmd_paths)
{
	pid_t	pid;
	char	**arguments;

	pid = fork();
	if (pid == 0)
	{
		close(0);
		close(1);
		dup2(fd1[IN], 0); // si on lit depuis l'entree standart on lira en fait dans notre pipe1.
		dup2(fd2[OUT], 1); //on "redirigie" la sortie standart dans notre pipe2. Maintenant, si on ecrit sur fd1 = 1, on ecrit dans notre pipe2.
		if (close(fd2[IN]) == -1)
			ft_perror_and_exit("close fd2[0]");
		if (close(fd1[IN]) == -1)
			ft_perror_and_exit("close fd1[0]");
		// close(fd1[0]);
		close(fd1[OUT]); // on ferme pipe 1 en ecriture pour lire dessus
		arguments = ft_split(cmd, ' ');
		(void) envp;
		execve(cmd_paths, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1 (pipe2).
		ft_perror_and_exit("execve even:");
	}
	wait(NULL);
	close(fd2[1]);
}
