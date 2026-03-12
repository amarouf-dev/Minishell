/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/05 01:23:55 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/25 13:18:30 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_heredoc(t_lexer *lexer)
{
	t_lexer	*tmp;
	int		i;

	i = 0;
	tmp = lexer;
	while (tmp)
	{
		if (tmp->token == HEREDOC)
			i++;
		tmp = tmp->next;
	}
	return (i);
}

void	heredoc_write(char *file_name, char *tmp3, int fd, char **env)
{
	int		j;
	char	**split;

	if (file_name[0] != '\"' && file_name[0] != '\'')
	{
		j = 0;
		split = split_herdoc(tmp3);
		while (split[j])
		{
			if (split[j][0] == '$')
				split[j] = heredoc_expander(env, split[j]);
			write(fd, split[j], ft_strlen(split[j]));
			j++;
		}
	}
	else
		write(fd, tmp3, ft_strlen(tmp3));
}

void	heredoc(char *file_red, char *path, char **env)
{
	int		fd;
	char	*tmp2;
	char	*tmp3;
	char	*file_name;

	fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0644);
	if (fd == -1)
		return ;
	file_name = ft_strrdup(file_red);
	while (1)
	{
		tmp3 = readline("> ");
		if (tmp3 == NULL)
			break ;
		tmp2 = remove_quotes(file_red);
		if (ft_herecmp(tmp2, tmp3))
			break ;
		heredoc_write(file_name, tmp3, fd, env);
		free(tmp3);
		write(fd, "\n", 1);
	}
	close(fd);
}

char	**ft_heredoc(t_lexer *lexer, t_list **ls_env)
{
	char	**fills;
	t_lexer	*tmp;
	int		i;
	int		pid;

	tmp = lexer;
	fills = name_file_heredoc(lexer);
	if (!fills)
		return (NULL);
	i = 0;
	err(pid = fork());
	if (pid == 0)
	{
		(signal(SIGINT, SIG_DFL), signal(SIGQUIT, SIG_DFL));
		while (tmp)
		{
			if (tmp->token == HEREDOC && tmp->next->token == WORD)
				heredoc(tmp->next->str, fills[i++], ft_list_to_str((*ls_env)));
			tmp = tmp->next;
		}
		exit(0);
	}
	else
		wait(NULL);
	return (fills);
}

int	check_herdoc(t_lexer **lexer, t_list **ls_env)
{
	char	**fills;
	t_lexer	*tmp;
	int		i;

	fills = ft_heredoc(*lexer, ls_env);
	if (!fills)
		return (0);
	i = 0;
	tmp = *lexer;
	while (tmp)
	{
		if (tmp->token == HEREDOC && tmp->next->token == WORD && fills[i])
		{
			tmp->next->str = ft_malloc(sizeof(char) * (ft_strlen(fills[i]) + 1),
					'a', false);
			ft_strlcpy(tmp->next->str, fills[i], ft_strlen(fills[i]) + 1);
			i++;
		}
		tmp = tmp->next;
	}
	return (1);
}
