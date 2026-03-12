/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_comands.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 23:25:26 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/25 18:53:52 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_str(char **str)
{
	char	**tmp;
	int		i;
	int		j;
	int		new_size;

	i = 0;
	j = 0;
	new_size = 0;
	while (str[i])
	{
		tmp = ft_split(str[i], ' ');
		j = 0;
		while (tmp[j])
			j++;
		new_size += j;
		free_strings(tmp);
		i++;
	}
	return (new_size);
}

void	add_new_command(t_parser *parser)
{
	int		i;
	int		j;
	int		k;
	char	**new_command;
	char	**tmp;

	k = 0;
	new_command = ft_malloc(sizeof(char *) * (count_str(parser->command) + 1),
			'a', false);
	i = 0;
	while (parser->command[i])
	{
		tmp = ft_split(parser->command[i], ' ');
		j = 0;
		while (tmp[j])
			new_command[k++] = ft_strrdup(tmp[j++]);
		free_strings(tmp);
		i++;
	}
	new_command[k] = NULL;
	i = 0;
	while (parser->command[i])
		parser->command[i++] = NULL;
	parser->command = new_command;
}

void	split_comands(t_parser **parser)
{
	t_parser	*tmp;

	tmp = *parser;
	while (tmp)
	{
		if (tmp->flag == 1)
			add_new_command(tmp);
		tmp = tmp->next;
	}
}
