#include "pipex.h"
#include <stdio.h>

int  main(int argc, char **argv, char **envp)
{
	pid_t  pid;
	int    i;
	int    fd1[2];
	char	**arguments;
	char	*path;

	if (argc == 1)
		return (0);
	i = 0;
	fd1[0] = open(argv[1], O_RDONLY); //ainsi si on lit depuis le pipe1, on va lire notre file1
	if (pipe(fd1) == -1) //on cree un pipe1 pour que execve lise
	{
		perror("pipe:");
		exit(EXIT_FAILURE);
	}
	pid = fork();
	if (pid == 0) 
	{
		close(0);
		dup2(fd1[0], 0); //on "redirigie" l'entrée standart dans notre pipe. Maintenant, si on lit sur fd1 = 0, on lit sur notre pipe1 (donc sur file1).
		close(fd1[1]);
		arguments = ft_split(argv[2], ' ');
		path = ft_strjoin("/usr/bin/", arguments[0]);
		printf("path = %s\n", path);
		execve(path, arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1.
		perror("execve:");
		exit(EXIT_FAILURE);
	}
	waitpid(pid, NULL, 1);
	printf("le fils a fini\n");
	close(fd1[0]);
	close(fd1[1]);
	return (0);
	//une fois que le fils a fini, le résultat de execve est dans le tube2.
	// ft_transfert(fd1, fd2); //on met les données du tube d'écriture (pipe2) dans le tube de lecture (pipe1)
}
// ft_writefd(fd1[0]); //on écrit ce qu'il se trouve dans le pipe vers l'entrée standart
