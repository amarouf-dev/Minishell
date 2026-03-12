/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/11 22:24:30 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/17 02:45:07 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_lexer(t_lexer **lexer)
{
	t_lexer	*tmp;

	while (*lexer)
	{
		tmp = *lexer;
		*lexer = (*lexer)->next;
		free(tmp->str);
		free(tmp);
	}
}

void	free_redirections(t_file_red *red)
{
	t_file_red	*tmp;

	while (red)
	{
		tmp = red;
		red = red->next;
		free(tmp->filename);
		free(tmp);
	}
}

void	free_parser(t_parser **parser)
{
	t_parser	*tmp;
	int			i;

	if (!parser || !*parser)
		return ;
	while (*parser)
	{
		tmp = *parser;
		*parser = (*parser)->next;
		if (tmp->command)
		{
			i = 0;
			while (tmp->command[i])
			{
				free(tmp->command[i]);
				i++;
			}
			free(tmp->command);
		}
		if (tmp->red)
			free_redirections(tmp->red);
		free(tmp);
	}
}

void	free_strings(char **strings)
{
	int	i;

	i = 0;
	while (strings[i])
	{
		free(strings[i]);
		i++;
	}
	free(strings);
}

void	close_fd(int fd[2])
{
	close(fd[0]);
	close(fd[1]);
}
