SRCS = \
ft_initializeheredoc.c\
ft_initializestructarg.c\
ft_cmd1simple.c\
ft_cmd1heredoc.c\
create_tempfile.c\
parsing/ft_parse.c\
main.c\
ft_pipex.c\
ft_cmd.c\
ft_cmdn.c\
ft_perror_and_exit.c\
parsing/ft_isfile1.c\
parsing/ft_iscmd.c\
free_and_exit_child.c\

OBJS = $(SRCS:.c=.o)

INCLUDE = includes

NAME = pipex

LIBRARY = libft/libft.a\

LIBDIR = -C ./libft

MAKELIB = make $(LIBDIR)

CC = cc

FLAGS = -Wall -Wextra -Werror -g3 -I$(INCLUDE)

all : $(NAME)

bonus : $(NAME)

.c.o:
	$(CC) $(FLAGS) -c $< -o $(<:.c=.o)

$(NAME) : $(OBJS) $(LIBRARY)
	$(CC) $(FLAGS) $(OBJS) $(LIBRARY) -o $(NAME)

$(LIBRARY) :
	$(MAKELIB)

clean : 
	rm -rf $(OBJS)
	make clean $(LIBDIR)

fclean : clean
	rm -rf $(NAME)
	make fclean $(LIBDIR)

re : fclean all

.PHONY: all clean fclean re