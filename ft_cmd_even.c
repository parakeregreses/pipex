#include "pipex.h"

ft_cmd_even(fd1, fd2, argc, argv, envp)
{
	pid_t	pid;
	char	**arguments;
	char	*path;
	int		fd_file1;

	fd_file1 = open(file1, O_RDONLY);

	pid = fork();
	if (pid == 0)
	{
		// close(0);
		dup2(fd_file1, 0) ; // si on lit depuis l'entree standart on lira en fait dans notre fichier.
		dup2(fd1[1], 1); //on "redirigie" la sortie standart dans notre pipe. Maintenant, si on ecrit sur fd1 = 1, on ecrit dans notre pipe1.
		close(fd1[0]);
		close(fd1[1]);
		arguments = ft_split(cmd, ' ');
		// arguments = ft_insert_last_line(arguments, file1);
		path = ft_strjoin("/usr/bin/", arguments[0]);
		execve(path, arguments, envp); //execve lit depuis fd=0 (file1) et met son résultat dans fd=1 (pipe).
		ft_perror_and_exit("execve:");
	}
	wait(NULL);
	close(fd1[1]);
}
