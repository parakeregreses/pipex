/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:48:56 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/05/28 13:08:10 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <stdio.h>
# include <stddef.h>
# include <fcntl.h>
# include <unistd.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <stdbool.h>
# include "libft.h"

typedef struct s_arg
{
	int		argc;
	char	**argv;
	char	**envp;
	int		hd;
}			t_arg;

typedef struct s_fds
{
	int	*fd1;
	int	*fd2;
}			t_fds;

int		ft_initializeheredoc(char *firstarg);
t_arg	ft_initializestructarg(int c, char **v, char **e, int hd);
char	**ft_parse(t_arg arg);
int		ft_isfile1(char *file1, int here_doc);
char	**ft_parsecmd(t_arg arg, int here_doc);
char	*ft_iscmd(char *cmd, char **envp);
void	ft_cmd1simple(int fd1[2], t_arg arg, char **cmd_paths);
void	ft_cmd1heredoc(int fd1[2], t_arg arg, char **cmd_paths);
int		create_tempfile(char *lim, char *filename, char **cmd_paths, t_arg arg);
char	*ft_tempfilename(void);
void	ft_cmdn(int fd[2], t_arg arg, char *cmd_paths, char **cmd);
void	ft_cmd(t_fds fds, t_arg arg, char **cmd_paths, int i);
void	ft_pipex(char ***cmd, t_arg arg);
void	ft_perror_and_exit(char *error, char **tab, t_arg arg);
void	free_and_exit_child(char **cmd_paths, t_arg arg);

enum e_booleen
{
	FALSE=0,
	TRUE=1
};

enum e_pipe
{
	IN=0,
	OUT=1
};

#endif
