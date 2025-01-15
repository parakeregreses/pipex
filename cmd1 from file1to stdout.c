#include "pipex.h"
#include <stdio.h>

int  main(int argc, char **argv, char **envp)
{
	pid_t  pid;
	char	**arguments;
	char	*path;

	if (argc == 1)
		return (0);
	pid = fork();
	if (pid == 0) 
	{
		arguments = ft_split(argv[2], ' ');
		arguments = ft_insert_last_line(arguments, argv[1]);
		path = ft_strjoin("/usr/bin/", arguments[0]);
		printf("path = %s\n", path);
		execve(path, arguments, envp);
		perror("execve:");
		exit(EXIT_FAILURE);
	}
	else
	wait(NULL);
	printf("le fils a fini\n");
	return (0);
}
