/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/13 19:33:39 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/26 12:19:23 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	process_tokens(t_lexer *tmp)
{
	int			count_word;
	int			ok;
	t_tokens	this_token;

	count_word = 0;
	ok = 0;
	while (tmp)
	{
		if (tmp->next && tmp->next->token != WORD && tmp->token != WORD)
		{
			this_token = tmp->token;
			if (tmp->next->token && tmp->next->token == this_token)
				return (0);
		}
		if (tmp->token == PIPE || tmp->token == REDIRECTION_APPEND
			|| tmp->token == REDIRECTION_IN || tmp->token == REDIRECTION_OUT
			|| tmp->token == HEREDOC)
			ok++;
		if (tmp->token == WORD)
			count_word++;
		tmp = tmp->next;
	}
	if (ok >= 1 && count_word == 0)
		return (0);
	return (1);
}

int	check_lexer(t_lexer **lexer)
{
	t_lexer	*tmp;
	t_lexer	*tmp2;

	if (lexer == NULL || *lexer == NULL)
		return (-1);
	tmp = *lexer;
	tmp2 = *lexer;
	if (!process_tokens(tmp) || !process_tokens2(tmp2))
		return (0);
	return (1);
}

int	check_syntax(t_lexer **lexer)
{
	if (check_lexer(lexer) == 0)
	{
		write(1, "Syntax error\n", 13);
		ft_status(2, true);
		return (0);
	}
	return (1);
}

void	remove_quotes_from_lexer(t_lexer *lexer)
{
	t_lexer	*tmp;
	int		ok;

	ok = 0;
	tmp = lexer;
	while (tmp)
	{
		if (tmp->token == WORD && ok == 0)
		{
			tmp->str = remove_quotes(tmp->str);
			ok = 1;
		}
		else if (tmp->token == WORD && tmp->prev->token != HEREDOC)
			tmp->str = remove_quotes(tmp->str);
		tmp = tmp->next;
	}
}

void	process_input(t_lexer **lexer, t_parser **parser, char *rd_history,
		t_list **ls_env)
{
	add_history(rd_history);
	isharat_2();
	if (!check_quotes(rd_history))
	{
		write(1, "Syntax error: unclosed quote\n", 30);
		ft_status(2, true);
		return ;
	}
	tokenize_input(lexer, rd_history);
	if (!*lexer)
		return ;
	if (check_herdoc(lexer, ls_env) == 0)
		return ;
	if (check_syntax(lexer) == 0)
		return ;
	fill_parser(*lexer, parser);
	edit_parser(parser, ls_env);
	remove_quotes_from_red(parser);
	if ((*parser)->flag == 1)
		split_comands(parser);
	ft_command_check(*parser, ls_env);
}
