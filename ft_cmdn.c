#include "pipex.h"
#include <stdio.h>

void ft_cmdn(int fd1[2], char *filename, char *cmd, char **envp)
{
	// pid_t  pid;

	// char	**arguments;
	// char	*path;

	// pid = fork();
	// if (pid == 0) 
	// {
	// 	dup2(fd1[1], 1); //on "redirigie" la sortie standart dans notre pipe. Maintenant, si on ecrit sur fd1 = 1, on ecrit dans notre pipe1.
	// 	close(fd1[0]);
	// 	close(fd1[1]);
	// 	arguments = ft_split(cmd, ' ');
	// 	arguments = ft_insert_last_line(arguments, filename);
	// 	path = ft_strjoin("/usr/bin/", arguments[0]);
	// 	execve(path, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1.
	// 	ft_perror_and_exit("execve:");
	// }
	// wait(NULL);
	// close(fd1[1]);
	// printf("le fils a fini cmd1, on a ferme le pipe1 en ecriture pour qu'il puisse etre lu dans la commande suivante\n");
	// while (read(fd1[0], &c, 1) > 0)
	// 	write(1, &c, 1);
	// close(fd1[0]);
}
