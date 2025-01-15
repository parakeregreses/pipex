#include "pipex.h"

void	ft_print_tab_char(char **text)
{
	int	i;

	i = 0;
	while (text[i] != NULL)
		printf("%s\n", text[i++]);
}