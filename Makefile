SRCS = ft_cmd1.c\
parsing/ft_parse.c\
main.c\
ft_cmd_even.c\
ft_cmdn.c\
ft_perror_and_exit.c\
parsing/ft_isfile1.c\
parsing/ft_isfile2.c\
parsing/ft_parsecmd.c\
parsing/ft_findpathline.c\
parsing/ft_ispathcmd.c\

OBJS = $(SRCS:.c=.o)

INCLUDE = includes

NAME = pipex

LIBRARY = libft/libft.a\

LIBDIR = -C ./libft

MAKELIB = make $(LIBDIR)

CC = cc

FLAGS = -Wall -Wextra -Werror -I$(INCLUDE)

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