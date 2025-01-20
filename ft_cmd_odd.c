#include "pipex.h"

void	ft_cmd_even(int fd1[2], int fd2[2], char *cmd, char **envp)
{
	pid_t	pid;
	char	**arguments;
	char	*path;

	pid = fork();
	if (pid == 0)
	{
		close(0);
		close(1);
		dup2(fd2[0], 0) ; // si on lit depuis l'entree standart on lira en fait dans notre pipe2.
		dup2(fd1[1], 1); //on "redirigie" la sortie standart dans notre pipe1. Maintenant, si on ecrit sur fd1 = 1, on ecrit dans notre pipe1.
		// close(fd1[0]);
		// close(fd1[1]);
		// close(fd1[0]);
		if (close(fd2[1]) == -1) // on ferme pipe 1 en ecriture pour lire dessus
			ft_perror_and_exit("close fd2[1]");		
		arguments = ft_split(cmd, ' ');
		path = ft_strjoin("/usr/bin/", arguments[0]);
		printf("path = \n");
		(void) envp;
		execve(path, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1 (pipe2).
		ft_perror_and_exit("execve even:");
	}
	wait(NULL);
	if (close(fd1[1]) == -1)
		ft_perror_and_exit("close fd2[1]");		
}
