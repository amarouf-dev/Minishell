
NAME = minishell
CFLAGS = -Wall -Wextra -Werror 
RM = rm -rf
CC = cc

SRC = buildins/cd.c buildins/echo.c buildins/export.c buildins/export2.c heredoc_2.c\
		standard/libft_funcs.c standard/libft_funcs4.c standard/libft_funcs2.c standard/libft_funcs3.c \
		standard/lincked_list_clear.c standard/lincked_list.c parsing/split_comands.c \
		parsing/parsing_helper.c parsing/parser.c parsing/parser_helper.c \
		 parsing/parsing.c parsing/expande_file.c parsing/expande_helper.c \
		parsing/lexer.c parsing/lexer_helper2.c parsing/lexer_helper.c\
		commands.c env_commands.c environment.c free.c minishell.c exitstatus.c\
		heredoc.c pipe.c standard/split.c single_multiple.c redirections.c \
		ft_malloc.c signals.c signals_child.c standard/libft_funcs5.c perms.c buildins/cd2.c
OSRC = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OSRC)
		 $(CC) $(CFLAGS) $(OSRC) -lreadline -o $(NAME)

clean:
	$(RM) $(OSRC)

fclean: clean 
		$(RM) $(NAME)
re: fclean all
