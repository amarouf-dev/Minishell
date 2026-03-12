/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expande_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/23 22:13:47 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/26 12:18:02 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*expand_variable(char *command, int *j, t_list **ls_env,
		t_parser **parser)
{
	int		k;
	char	*new_expand;
	char	*expanded;

	new_expand = NULL;
	k = *j + 1;
	if (command[k] == '\0')
	{
		return (ft_strrdup("$"));
	}
	while (command[k] && command[k] != ' ' && command[k] != '\t'
		&& command[k] != '\'' && command[k] != '\"' && command[k] != '$'
		&& command[k] != '=')
	{
		if (command[(*j) + 1] == '?')
		{
			(*j)++;
			return (ft_itoa(ft_status(0, false)));
		}
		k++;
	}
	new_expand = ft_subbstr(command, *j + 1, k - 1);
	expanded = ft_expand(new_expand, ls_env, parser);
	*j = k - 1;
	return (expanded);
}

char	*ft_expand(char *var_name, t_list **ls_env, t_parser **parser)
{
	char	**env;
	char	*var;
	int		i;
	int		j;
	char	*tmp;

	(*parser)->flag = 1;
	i = 0;
	j = 0;
	env = ft_list_to_str((*ls_env));
	while (env[i])
	{
		if (ft_strncmp(env[i], var_name, ft_super_strlen(env[i], '=')) == 0)
		{
			var = ft_strrdup(env[i]);
			while (var[j] && var[j] != '=')
				j++;
			if (var[j] != '\0')
				j++;
			tmp = ft_strrdup(&var[j]);
			return (tmp);
		}
		i++;
	}
	return (ft_strrdup(""));
}

void	remove_quotes_from_red(t_parser **parser)
{
	t_parser	*tmp;
	t_file_red	*tmp2;

	tmp = *parser;
	while (tmp)
	{
		tmp2 = tmp->red;
		while (tmp2)
		{
			tmp2->filename = remove_quotes(tmp2->filename);
			tmp2 = tmp2->next;
		}
		tmp = tmp->next;
	}
}
