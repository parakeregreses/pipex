/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaineb <jlaineb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 10:48:56 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/04/02 19:21:40 by jlaineb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
#include <stdio.h>
#include <stddef.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>
#include "libft/libft.h"

char	**ft_parse(int argc, char **argv, int here_doc, char **envp);
// char	*ft_strjoinfree(char const *s1, char const *s2);
char	**ft_insert_last_line(char **text, char *line);
void	ft_perror_and_exit(char *error);
void	ft_cmd1(int fd1[2], char *filename, char *cmd, char **envp);
void 	ft_cmdn(int fd1[2], char *filename, char *cmd, char **envp);
void 	ft_cmdi(int fd1[2], char *cmd, char **envp);
void	ft_cmd_even(int fd1[2], int fd2[2], char *cmd, char **envp);
int		ft_isfile1(char **argv, int here_doc);
int		ft_isfile2(int argc, char **argv);
char	**ft_parse_cmd(int argc, char **argv, int here_doc, char **envp);
char 	*ft_findpathline(char **envp);
char 	*ft_ispathcmd(char *cmd, char **envp);

enum booleen
{
	FALSE=0,
    TRUE=1
};

#endif
