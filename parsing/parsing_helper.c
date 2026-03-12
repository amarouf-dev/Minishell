/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 00:15:31 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/24 23:23:48 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_parser	*create_parser_node(void)
{
	t_parser	*node;

	node = ft_malloc(sizeof(t_parser), 'a', false);
	if (!node)
		return (NULL);
	node->command = NULL;
	node->red = NULL;
	node->next = NULL;
	node->flag = 0;
	return (node);
}

t_file_red	*create_file_red_node(t_tokens type, char *filename)
{
	t_file_red	*node;

	node = ft_malloc(sizeof(t_file_red), 'a', false);
	if (!node)
		return (NULL);
	node->typeoffile = type;
	node->filename = ft_strrdup(filename);
	node->next = NULL;
	return (node);
}

int	check_quotes(char *str)
{
	bool	in_double_quote;
	bool	in_single_quote;
	int		i;

	in_double_quote = false;
	in_single_quote = false;
	i = 0;
	while (str[i])
	{
		if (str[i] == '"' && !in_single_quote)
			in_double_quote = !in_double_quote;
		else if (str[i] == '\'' && !in_double_quote)
			in_single_quote = !in_single_quote;
		i++;
	}
	if (in_double_quote || in_single_quote)
		return (0);
	return (1);
}

char	*remove_quotes(char *str)
{
	int		in_single_quote;
	int		in_double_quote;
	int		i;
	int		j;
	char	*str2;

	in_single_quote = 0;
	in_double_quote = 0;
	str2 = ft_malloc(sizeof(char) * (ft_strlen(str) + 1), 'a', false);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == '\'' && in_double_quote == 0)
			in_single_quote = !in_single_quote;
		else if (str[i] == '"' && in_single_quote == 0)
			in_double_quote = !in_double_quote;
		else
			str2[j++] = str[i];
		i++;
	}
	str2[j] = '\0';
	return (str2);
}

char	*remove_double_quotes(char *str)
{
	int		i;
	int		j;
	char	*str2;
	int		flag;

	str2 = ft_malloc(sizeof(char) * (ft_strlen(str) + 1), 'a', false);
	i = 0;
	j = 0;
	flag = 0;
	while (str[i] && flag < 2)
	{
		if (str[i] == '\"')
			flag++;
		else
			str2[j++] = str[i];
		i++;
	}
	str2[j] = '\0';
	return (str2);
}
