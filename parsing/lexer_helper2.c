/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_helper2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 02:50:30 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/25 18:57:45 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	skip_whitespace(char *rd_history, int *i)
{
	while (rd_history[*i] != '\0' && (rd_history[*i] == ' '
			|| rd_history[*i] == '\t'))
		(*i)++;
}

void	handle_quoted_word(t_lexer **head, char *rd_history, int *i)
{
	int		j;
	char	*word;
	char	*tmp;

	j = *i + 1;
	while (rd_history[j] != '\0')
	{
		if (rd_history[j] == rd_history[*i] && (rd_history[j + 1] == ' '
				|| rd_history[j + 1] == '\0'))
			break ;
		j++;
	}
	tmp = ft_subbstr(&rd_history[*i], 0, j - *i + 1);
	word = tmp;
	add_token_to_collection(head, create_lexer_token(word, WORD));
	*i = j;
	if (rd_history[*i] != '\0')
		*i = j + 1;
}

void	handle_quoted_section(char *rd_history, int *j)
{
	char	c;

	c = rd_history[*j];
	(*j)++;
	while (rd_history[*j] != '\0' && rd_history[*j] != '|'
		&& ft_strncmp(&rd_history[*j], ">>", 2) != 0 && rd_history[*j] != '<'
		&& rd_history[*j] != '>' && ft_strncmp(&rd_history[*j], "<<", 2) != 0)
	{
		if (rd_history[*j] == c && (rd_history[*j + 1] == ' '
				|| rd_history[*j + 1] == '\0'))
			break ;
		(*j)++;
	}
}

void	handle_unquoted_word(t_lexer **head, char *rd_history, int *i)
{
	int		j;
	char	*word;
	char	*tmp;

	j = *i;
	while (rd_history[j] != '\0' && rd_history[j] != ' '
		&& rd_history[j] != '\t' && rd_history[j] != '|'
		&& ft_strncmp(&rd_history[j], ">>", 2) != 0 && rd_history[j] != '<'
		&& rd_history[j] != '>' && ft_strncmp(&rd_history[j], "<<", 2) != 0)
	{
		if (rd_history[j] == '\'' || rd_history[j] == '\"')
			handle_quoted_section(rd_history, &j);
		if (rd_history[j] != '\0')
			j++;
	}
	if (j > *i)
	{
		tmp = ft_substr(&rd_history[*i], 0, j - *i);
		word = tmp;
		add_token_to_collection(head, create_lexer_token(word, WORD));
		free(tmp);
		*i = j;
	}
}
