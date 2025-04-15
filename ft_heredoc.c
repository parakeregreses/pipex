#include "includes/pipex.h"

char *ft_tempfile(void)
{
	char *tempfilename;
	char	*un;

	tempfilename = ft_strdup("tempfile");
	while (access(tempfilename, F_OK) == 0)
	{
		un = ft_strdup("1");
		tempfilename = ft_strjoinfree(tempfilename, un);
	}
	return (tempfilename);
}

void	ft_heredoc(char *limiter)
{
	char 	*tempfilename;
	char 	*line;
	int		fd_tempfile;

	tempfilename = ft_tempfile();
	fd_tempfile = open(tempfilename, O_RDONLY | O_CREAT,  0666);
	line = get_next_line(1);
	while (ft_strnstr(line, limiter, ft_strlen(line)) == NULL)
	{
		write(fd_tempfile, &line, ft_strlen(line));
		line = get_next_line(1);
	}
}

int	main(void)
{
	ft_heredoc("hello");
}