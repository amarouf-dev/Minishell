/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/24 20:10:07 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 13:11:32 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include <dirent.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>
# define RED "\033[31m"
# define RESET "\033[0m"
# define YELLOW "\033[33m"
# define GREEN "\033[32m"
# define BOLD "\033[1m"
# define BR "\033[106m"
# define BG "\033[40m"
# define BLACK "\033[30m"

typedef enum e_tokens
{
	WORD,
	PIPE,
	REDIRECTION_APPEND,
	REDIRECTION_IN,
	REDIRECTION_OUT,
	HEREDOC,
}						t_tokens;

typedef struct s_garbage
{
	void				*data;
	bool				is_free;
	struct s_garbage	*next;
}						t_garbage;

typedef struct s_lexer
{
	char				*str;
	t_tokens			token;
	int					i;
	struct s_lexer		*next;
	struct s_lexer		*prev;
}						t_lexer;

typedef struct s_export
{
	char				*str;
	int					index;
}						t_export;

typedef struct s_file_red
{
	t_tokens			typeoffile;
	char				*filename;
	struct s_file_red	*next;
}						t_file_red;

typedef struct s_parser
{
	char				**command;
	t_file_red			*red;
	int					flag;
	struct s_parser		*next;
}						t_parser;

typedef struct s_list
{
	int					index;
	struct s_list		*next;
	char				*data;
	int					std_in;
	int					std_out;
}						t_list;

typedef struct s_cmd
{
	char				**cmd1;
	char				*cmd2;
	int					pid;
	char				**envp;
}						t_cmd;

typedef struct s_expand_params
{
	t_list				**env_list;
	t_parser			**parser;
	char				*result_command;
}						t_expand_params;

int						fl_check(t_parser *parser);
void					cd_no_dir(int err, char *str);
void					ft_cd_command(char **command, t_list **ls_env);
void					ft_home_cd(char *home_path, char **command);
int						ft_checkslash(char *cmd2, int flag);
char					*commandcheck(char **envp, char *cmd2);
int						ft_memcmp(const void *s1, const void *s2, size_t n);
char					**ft_split(char const *s, char c);
char					*ft_strdup(const char *s1);
char					*ft_strjoin(char const *s1, char const *s2);
size_t					ft_strlen(const char *s);
char					*ft_strnstr(const char *haystack, const char *needle,
							size_t len);
void					free_strings(char **strings);
char					*ft_substr(const char *s, unsigned int start,
							size_t len);
char					*ft_strrchr(const char *s, int c);
char					*ft_strchr(const char *s, int c);
void					close_fd(int fd[2]);
int						ft_isalpha(int c);
size_t					ft_super_strlen(const char *s, char c);
int						ft_strcmp(const char *s1, const char *s2);
void					*ft_malloc(size_t size, char alloc, bool is_free);
int						ft_isdigit(int c);
char					*ft_strjjoin(char const *s1, char const *s2);
t_list					*ft_lstnew(char *ontent);
char					**ft_list_to_str(t_list *env);
void					ft_lstadd_back(t_list **lst, t_list *new);
void					ft_lstclear(t_list **lst);
void					ft_lstdelone(t_list *lst);
int						ft_lstsize(t_list *lst);
t_list					*ft_lstlast(t_list *lst);
char					*ft_strrdup(const char *s1);
void					ft_putstr_fd(char *s, int fd);
int						ft_strncmp(const char *s1, const char *s2, size_t n);
int						ft_parsersize(t_parser *lst);
t_list					*ft_lsttnew(char *content, int index);
void					ft_command_check(t_parser *parser, t_list **ls_env);
void					ft_pwd_command(void);
void					ft_cd_command(char **command, t_list **ls_env);
void					ft_echo_command(char **command);
void					ft_env_command(t_list *env);
void					ft_export_command(char *split, t_list **env);
void					ft_unset_command(char *split, t_list **env);
int						ft_buildins(char **command, t_list **ls_env);
void					err(int r);
int						ft_check_perm(char *filename);
void					ft_unset(char **command, t_list **ls_env);
void					ft_export(char **command, t_list **env);
int						ft_single_command(t_parser *parser, t_list **ls_env);
void					ft_expander_command(char *command, t_list **ls_env);
int						ft_status(int status, bool valid);
int						ft_fileopen(t_parser *parser, int fd);
int						ft_check_open(t_parser *parser, int std_in);
void					ft_exitstatus(int status);
int						check_valid(char *split);
char					*ft_findpath(char **env);
char					*ft_checkaccess(char **env, char *cmd);
t_list					*fill_envp(char **env);
char					*ft_find_env_value(char *var_name, char **env,
							int *is_invalid);
int						check_fok(char *filename);
int						shell_commands(char **split, t_list *env);
void					minishell(t_list *ls_env);
int						ft_fileopen2(t_parser *parser, int fd);
int						open_files(t_parser *parser);
int						ft_redirection(t_file_red *red, int fd);
int						ft_first_command(t_parser *parser, t_list **ls_env,
							int fd[2]);
int						ft_all_commands(t_parser *parser, t_list **ls_env,
							int p[2]);
void					ft_close_std(int std_in, int std_out);
int						ft_last_command(t_parser *parser, t_list **ls_env,
							int p[2]);
int						check_permission(char *filename, char perm);
int						ft_strncmp(const char *s1, const char *s2, size_t n);
char					*heredoc_expander(char **env, char *var_name);
int						ft_atoi(char *str);
int						ft_checkread_write(char *filename, char perm);
void					add_token_to_collection(t_lexer **head,
							t_lexer *new_token);
t_lexer					*create_lexer_token(char *str, t_tokens token);
void					tokenize_input(t_lexer **head, char *rd_history);
void					fill_parser(t_lexer *lexer, t_parser **parser);
void					add_command(t_parser **parser, char *cmd,
							int command_count);
void					add_file_red(t_parser **parser, t_tokens type,
							char *filename);
int						count_commands(t_lexer *head);
t_parser				*create_parser_node(void);
t_file_red				*create_file_red_node(t_tokens type, char *filename);
void					free_parser(t_parser **parser);
void					free_lexer(t_lexer **lexer);
int						check_quotes(char *str);
char					*remove_quotes(char *str);
t_file_red				*create_file_red_node(t_tokens type, char *filename);
t_parser				*create_parser_node(void);
int						process_tokens(t_lexer *lexer);
int						check_lexer(t_lexer **lexer);
int						check_syntax(t_lexer **lexer);
void					process_input(t_lexer **lexer, t_parser **parser,
							char *rd_history, t_list **ls_env);
void					sigint_handler(int sig);
void					sigint_handler(int sig);
void					handle_pipe_token(t_parser **current_parser);
void					handle_word_token(t_lexer *current,
							t_parser **current_parser);
void					process_tokens_parser(t_lexer *lexer,
							t_parser **parser);
void					lexer_handle_heredoc_token(t_lexer **head, int *i);
void					lexer_handle_redirection_out_token(t_lexer **head,
							int *i);
void					lexer_handle_redirection_in_token(t_lexer **head,
							int *i);
void					lexer_handle_pipe_token(t_lexer **head, int *i);
void					lexer_handle_redirection_append_token(t_lexer **head,
							int *i);
void					lexer_handle_word_token(t_lexer **head,
							char *rd_history, int *i);
void					sig_chilld(void);
char					**ft_heredoc(t_lexer *lexer, t_list **ls_env);
int						process_tokens2(t_lexer *tmp);
void					sigint_handler(int sig);
int						check_herdoc(t_lexer **lexer, t_list **ls_env);
char					*ft_strlcpy(char *dst, const char *src, size_t dstsize);

char					**name_file_heredoc(t_lexer *lexer);
int						ft_herecmp(char *s1, char *s2);
int						check_aout(char *cmd2);
void					nf(int err, char *name);
void					skip_whitespace(char *rd_history, int *i);
void					handle_quoted_word(t_lexer **head, char *rd_history,
							int *i);
void					handle_unquoted_word(t_lexer **head, char *rd_history,
							int *i);
void					isharat(void);
void					isharat_2(void);
void					edit_parser(t_parser **parser, t_list **ls_env);
char					*ft_expand(char *var_name, t_list **ls_env,
							t_parser **parser);
char					*ft_helper_expand(char *str, int *j);
char					*ft_subbstr(const char *s, unsigned int start,
							size_t len);

char					*remove_double_quotes(char *str);
char					*expand_variable(char *command, int *j, t_list **ls_env,
							t_parser **parser);

char					*expand_part(char *command, int *index,
							t_expand_params *params);
void					sig_chilld(void);
char					*ft_itoa(int n);
void					remove_quotes_from_red(t_parser **parser);
char					**split_herdoc(char *str);
int						count_heredoc(t_lexer *lexer);
void					split_comands(t_parser **parser);

#endif
