#include "pipex.h"

t_arg	ft_initializestructarg(int argc, char **argv, char **envp)
{
	t_arg	arg;

	arg.argc = argc;
	arg.argv = argv;
	arg.envp = envp;
	return (arg);
}