/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 18:50:46 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/25 10:35:10 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_expander_command(char *command, t_list **ls_env)
{
	int		i;
	char	**cmd;

	i = 0;
	while (command[i])
	{
		if (command[i] == '/')
		{
			ft_putstr_fd(command, 2);
			ft_putstr_fd(": No such file or directory\n", 2);
			return ;
		}
		i++;
	}
	cmd = ft_split(command, ' ');
	printf("cmd[0] = %s\n", cmd[0]);
	if (ft_buildins(cmd, ls_env))
		return ;
	else
		shell_commands(cmd, (*ls_env));
}

int	count_split_herdoc(char *str)
{
	int	i;
	int	size;

	i = 0;
	size = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '$')
		{
			while (str[i] && str[i] != ' ' && str[i] != '\'' && str[i] != '\"')
				i++;
			size++;
			continue ;
		}
		else if (str[i] != '$')
		{
			while (str[i] && str[i] != '$')
				i++;
			size++;
			continue ;
		}
		i++;
	}
	return (size);
}

char	**split_by_dollar(char *str, int *i, int *k, char **split)
{
	int	j;

	j = *i;
	while (str[j] && str[j] != ' ' && str[j] != '\'' && str[j] != '\"')
		j++;
	split[*k] = ft_subbstr(str, *i, j - *i);
	(*k)++;
	*i = j;
	return (split);
}

char	**split_by_non_dollar(char *str, int *i, int *k, char **split)
{
	int	j;

	j = *i;
	while (str[j] && str[j] != '$')
		j++;
	split[*k] = ft_subbstr(str, *i, j - *i);
	(*k)++;
	*i = j;
	return (split);
}

char	**split_herdoc(char *str)
{
	int		i;
	int		k;
	char	**split;

	i = 0;
	k = 0;
	split = ft_malloc(sizeof(char *) * (count_split_herdoc(str) + 1), 'a',
			false);
	while (str[i])
	{
		if (str[i] == '$')
		{
			split = split_by_dollar(str, &i, &k, split);
			continue ;
		}
		else if (str[i] != '$')
		{
			split = split_by_non_dollar(str, &i, &k, split);
			continue ;
		}
		i++;
	}
	split[k] = NULL;
	return (split);
}
