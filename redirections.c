/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 16:27:15 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 10:29:30 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_redirection(t_file_red *red, int fd)
{
	if (red->typeoffile == REDIRECTION_OUT
		|| red->typeoffile == REDIRECTION_APPEND)
	{
		if (dup2(fd, 1) == -1 || close(fd) == -1)
			(ft_malloc(0, 'f', true), exit(1));
		return (1);
	}
	else if (red->typeoffile == REDIRECTION_IN || red->typeoffile == HEREDOC)
	{
		if (dup2(fd, 0) == -1 || close(fd) == -1)
			(ft_malloc(0, 'f', true), exit(1));
		return (0);
	}
	return (-99);
}

void	open_close_fd(t_parser *parser)
{
	int	fd;

	fd = open(parser->red->filename, O_CREAT | O_RDWR, 0644);
	if (fd == -1)
		(ft_malloc(0, 'f', true), exit(1));
	if (close(fd) == -1)
		(ft_malloc(0, 'f', true), exit(1));
}

int	open_files(t_parser *parser)
{
	int	fd;

	fd = 12;
	while (parser->red->next
		&& parser->red->typeoffile == parser->red->next->typeoffile)
	{
		if (parser->red->typeoffile == REDIRECTION_IN)
		{
			if (check_permission(parser->red->filename, 'r') == -1337)
				return (-1337);
		}
		open_close_fd(parser);
		parser->red = parser->red->next;
	}
	fd = ft_fileopen(parser, fd);
	return (fd);
}
