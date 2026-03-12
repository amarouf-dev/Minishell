/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perms.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 18:04:37 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 10:38:55 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_permission(char *filename, char perm)
{
	if (access(filename, F_OK) == 0)
	{
		if (perm == 'r')
		{
			if (access(filename, R_OK) != 0)
			{
				ft_putstr_fd(filename, 2);
				ft_putstr_fd(": : Permission denied\n", 2);
				return (ft_status(1, true), -1337);
			}
		}
		if (perm == 'w')
		{
			if (access(filename, W_OK) != 0)
			{
				ft_putstr_fd(filename, 2);
				ft_putstr_fd(": : Permission denied\n", 2);
				return (ft_status(1, true), -1337);
			}
		}
	}
	return (0);
}

int	ft_fileopen2(t_parser *parser, int fd)
{
	if (parser->red->typeoffile == HEREDOC)
		fd = open(parser->red->filename, O_RDWR, 0777);
	else if (parser->red->typeoffile == REDIRECTION_APPEND)
	{
		if (check_permission(parser->red->filename, 'w') == -1337)
			return (-1337);
		if (access(parser->red->filename, F_OK) != 0)
			fd = open(parser->red->filename, O_RDWR | O_CREAT | O_APPEND, 0644);
		else
			fd = open(parser->red->filename, O_WRONLY | O_APPEND, 0644);
	}
	return (fd);
}

int	check_fok(char *filename)
{
	ft_putstr_fd(filename, 2);
	ft_putstr_fd(": No such file or directory\n", 2);
	ft_status(1, true);
	return (-1337);
}
