SRCS = ft_cmd1.c\
ft_parse.c\
main.c\
ft_cmd_even.c\
ft_cmdn.c\
ft_perror_and_exit.c\
ft_isfile1.c\
ft_isfile2.c\
ft_parse_cmd.c\
ft_findpathline.c\
ft_ispathcmd.c\

OBJS = $(SRCS:.c=.o)

INCLUDE = pipex.h\
libft/libft.h

NAME = pipex

LIBRARY = libft/libft.a\

LIBDIR = -C ./libft

MAKELIB = make $(LIBDIR)

CC = cc

FLAGS = -Wall -Wextra -Werror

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