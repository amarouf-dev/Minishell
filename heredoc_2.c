/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 17:34:36 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 09:08:45 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*heredoc_expander(char **env, char *var_name)
{
	char	*var;
	int		j;
	char	*str_expande;

	j = 0;
	var_name = var_name + 1;
	while (env[j])
	{
		var = ft_subbstr(env[j], 0, ft_super_strlen(env[j], '='));
		if (ft_strcmp(var_name, var) == 0)
		{
			free(var);
			str_expande = ft_strrdup((ft_strchr(env[j], '=') + 1));
			return (str_expande);
		}
		free(var);
		j++;
	}
	return (ft_strrdup(""));
}

char	**name_file_heredoc(t_lexer *lexer)
{
	char	**fills;
	t_lexer	*tmp;
	char	*tmp1;
	int		i;

	i = 0;
	fills = ft_malloc(sizeof(char *) * (count_heredoc(lexer) + 1), 'a', false);
	tmp = lexer;
	while (tmp)
	{
		if (tmp->token == HEREDOC && tmp->next->token == WORD)
		{
			if (check_quotes(tmp->next->str) == 0)
				return (write(1, "Syntax error: unclosed quote\n", 30), NULL);
			tmp1 = ft_strjjoin("/tmp/", lexer->next->str);
			tmp1 = ft_strjjoin(tmp1, ttyname(0) + 9);
			fills[i++] = ft_malloc(sizeof(char) * (ft_strlen(tmp1) + 1), 'a',
					false);
			(ft_strlcpy(fills[i - 1], tmp1, ft_strlen(tmp1) + 1));
		}
		tmp = tmp->next;
	}
	return (fills);
}

int	ft_checkslash(char *cmd2, int flag)
{
	int	i;

	i = 0;
	while (cmd2[i])
	{
		if (cmd2[i] != '/')
		{
			flag = 0;
			break ;
		}
		i++;
	}
	return (flag);
}

int	ft_check_perm(char *filename)
{
	if (access(filename, F_OK) == -1)
	{
		ft_putstr_fd(filename, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		ft_status(1, true);
		return (1);
	}
	if (access(filename, W_OK) == -1)
	{
		ft_putstr_fd(filename, 2);
		ft_putstr_fd(": Permission denied\n", 2);
		ft_status(1, true);
		return (1);
	}
	return (0);
}

void	nf(int err, char *name)
{
	if (err == -1)
	{
		ft_putstr_fd(name, 2);
		ft_putstr_fd(": Command not found\n", 2);
		exit(127);
	}
}
