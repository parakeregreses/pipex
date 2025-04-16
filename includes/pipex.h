/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:48:56 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/15 19:37:55 by jlaineb          ###   ########.fr       */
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
}			t_arg;

int		ft_initializeheredoc(char *firstarg);
t_arg	ft_initializestructarg(int argc, char **argv, char **envp);
char	**ft_parse(t_arg arg, int here_doc);
int		ft_isfile1(char *file1, int here_doc);
char	**ft_parsecmd(t_arg arg, int here_doc);
char	*ft_iscmd(char *cmd, char **envp);
char	**ft_insert_last_line(char **text, char *line);
void	ft_perror_and_exit(char *error);
void	ft_cmd1(int fd1[2], char *filename, char *cmd, char **envp, char **cmd_paths);
void	ft_cmd1heredoc(int fd1[2], char *limiter, char *command, char **envp, char **cmd_paths);
void	ft_cmdn(int fd1[2], char *filename, char *cmd, char **envp, char *cmd_paths, int here_doc);
void	ft_cmd(int fd1[2], int fd2[2], char *cmd, char **envp, char *cmd_paths);
void	ft_pipex(char ***cmd, int here_doc, int argc, char **argv, char **envp);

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
