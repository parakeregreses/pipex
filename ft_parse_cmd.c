#include "pipex.h"

char	**ft_parse_cmd(int argc, char **argv, int here_doc, char **envp)
{
	int		i;
	int		n_command;
	char	**commands;

	n_command = argc - 3 - here_doc;
	commands = malloc(sizeof(char *) * (n_command + 1));
	i = 2 + here_doc;
	while (i < argc - 1)
	{
		commands[i - 2 - here_doc] = ft_ispathcmd(argv[i], envp);
		if (commands[i - 2 - here_doc] == NULL)
		{
			ft_free_tab((void **)commands);
			return (NULL);
		}
		i++;
	}
	return (commands);
}