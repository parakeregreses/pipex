#include "pipex.h"
void	ft_free_tab(void **tab);
void	ft_print_tab_char(char **text);
//Our has one or more line and ends with a NULL line, we want to insert a text with "line" at the end, followed by NULL

//returns number of lines in text, not counting NULL
static int	ft_count_lines(char **text)
{
	int i;

	i = 0;
	while (text[i] != NULL)
		i++;
	return (i);
}

char	**ft_insert_last_line(char **text, char *line)
{
	int 	nlines;
	char	**new_text;
	int		i;

	nlines = ft_count_lines(text);
	new_text = malloc(sizeof(char *) * (nlines + 2));
	i = 0;
	while (i < nlines)
	{
		new_text[i] = strdup(text[i]);
		i++;
	}
	new_text[i++] = strdup(line);
	new_text[i] = NULL;
	ft_free_tab((void **)text);
	return (new_text);
}
