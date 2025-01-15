#include "pipex.h"
#include <stdio.h>

int  main(int argc, char **argv, char **envp)
{
	int		fd1[2];
	char	c;

	if (ft_parse(argc, argv) == 0)
		return (0);
	if (pipe(fd1) == -1) //on cree un pipe1 pour que execve lise
		ft_perror_and_exit("pipe :");
	ft_cmd1(fd1, argv[1], argv[2], envp);
	ft_cmdn(fd1, argv[argc - 1], argv[argc - 2], envp);
	printf("on lit dans le pipe\n");
	while (read(fd1[0], &c, 1) > 0)
		write(1, &c, 1);
	close(fd1[0]);
	return (0);
}
