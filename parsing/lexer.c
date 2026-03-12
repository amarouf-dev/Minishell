/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/08 10:50:57 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/23 11:09:03 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_lexer	*create_lexer_token(char *str, t_tokens token)
{
	t_lexer	*new_token;

	new_token = (t_lexer *)ft_malloc(sizeof(t_lexer), 'a', false);
	if (!new_token)
		return (NULL);
	new_token->str = ft_strrdup(str);
	if (!new_token->str)
	{
		free(new_token);
		return (NULL);
	}
	new_token->token = token;
	new_token->i = 0;
	new_token->next = NULL;
	new_token->prev = NULL;
	return (new_token);
}

void	add_token_to_collection(t_lexer **head, t_lexer *new_token)
{
	t_lexer	*current;

	if (!*head)
	{
		*head = new_token;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	new_token->i = current->i + 1;
	current->next = new_token;
	new_token->prev = current;
}

void	lexer_handle_word_token(t_lexer **head, char *rd_history, int *i)
{
	skip_whitespace(rd_history, i);
	if (rd_history[*i] == '\"' || rd_history[*i] == '\'')
		handle_quoted_word(head, rd_history, i);
	else
		handle_unquoted_word(head, rd_history, i);
}

void	tokenize_input(t_lexer **head, char *rd_history)
{
	int	i;

	i = 0;
	while (rd_history && rd_history[i])
	{
		if (rd_history[i] == ' ' || rd_history[i] == '\t')
			i++;
		else if (rd_history[i] == '|')
			lexer_handle_pipe_token(head, &i);
		else if (ft_strncmp(&rd_history[i], ">>", 2) == 0)
			lexer_handle_redirection_append_token(head, &i);
		else if (rd_history[i] == '<' && rd_history[i + 1] != '<')
			lexer_handle_redirection_in_token(head, &i);
		else if (rd_history[i] == '>' && rd_history[i + 1] != '>')
			lexer_handle_redirection_out_token(head, &i);
		else if (ft_strncmp(&rd_history[i], "<<", 2) == 0)
			lexer_handle_heredoc_token(head, &i);
		else
			lexer_handle_word_token(head, rd_history, &i);
	}
	free(rd_history);
}
