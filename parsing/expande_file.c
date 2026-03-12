/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expande_file.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/23 08:43:21 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/26 13:15:54 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_helper_expand(char *str, int *j)
{
	static int	a;
	int			i;

	i = *j;
	a = *j;
	while (str[i])
	{
		if (str[i] == '\'')
		{
			i++;
			while (str[i] && str[i] != '\'')
				i++;
			if (str[i] == '\0')
				break ;
		}
		if (str[i] == '$' && str[i + 1] != '\0' && \
			str[i + 1] != ' ' && str[i + 1] != '\t' && \
			str[i + 1] != '\'' && str[i + 1] != '\"' && str[i + 1] != '=')
			break ;
		i++;
	}
	*j = i;
	(*j)--;
	return (ft_subbstr(str, a, i - a));
}

char	*expand_part(char *command, int *index, t_expand_params *params)
{
	char	*expanded;
	char	*expanded_part;

	if (command[*index] != '$')
	{
		expanded_part = ft_helper_expand(command, index);
		if (params->result_command == NULL)
			params->result_command = ft_strrdup(expanded_part);
		else
			params->result_command = ft_strjjoin(params->result_command,
					expanded_part);
	}
	else
	{
		expanded = expand_variable(command, index, params->env_list,
				params->parser);
		if (params->result_command == NULL)
			params->result_command = expanded;
		else
			params->result_command = ft_strjjoin(params->result_command,
					expanded);
	}
	return (params->result_command);
}

char	*process_command(char *command, t_list **env_list, t_parser **parser)
{
	int				index;
	t_expand_params	params;

	params.env_list = env_list;
	params.result_command = NULL;
	params.parser = parser;
	index = 0;
	while (command[index])
	{
		params.result_command = expand_part(command, &index, &params);
		index++;
	}
	return (params.result_command);
}

void	process_parser_commands(t_parser *tmp_parser, t_list **ls_env,
		t_parser **parser)
{
	int		i;
	char	*new_command;

	i = 0;
	while (tmp_parser->command[i])
	{
		new_command = process_command(tmp_parser->command[i], ls_env, parser);
		new_command = remove_quotes(new_command);
		tmp_parser->command[i] = ft_strrdup(new_command);
		i++;
	}
}

void	edit_parser(t_parser **parser, t_list **ls_env)
{
	t_parser	*tmp_parser;

	tmp_parser = *parser;
	while (tmp_parser)
	{
		if (tmp_parser->command)
			process_parser_commands(tmp_parser, ls_env, parser);
		tmp_parser = tmp_parser->next;
	}
}
