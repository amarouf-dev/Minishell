/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exitstatus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 18:54:33 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 13:11:15 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exitstatus(int status)
{
	if (WIFEXITED(status))
		ft_status(WEXITSTATUS(status), true);
	else if (WIFSIGNALED(status))
		ft_status(128 + WTERMSIG(status), true);
}

int	ft_fileopen(t_parser *parser, int fd)
{
	if (fl_check(parser) == -1337)
		return (-1337);
	if (parser->red->typeoffile == HEREDOC
		|| parser->red->typeoffile == REDIRECTION_APPEND)
		fd = ft_fileopen2(parser, fd);
	else if (parser->red->typeoffile == REDIRECTION_IN)
	{
		if (check_permission(parser->red->filename, 'r') == -1337)
			return (-1337);
		if (access(parser->red->filename, F_OK) == 0)
			fd = open(parser->red->filename, O_RDONLY, 0644);
		else
			check_fok(parser->red->filename);
	}
	else
	{
		if (check_permission(parser->red->filename, 'w') == -1337)
			return (-1337);
		if (access(parser->red->filename, F_OK) != 0)
			fd = open(parser->red->filename, O_CREAT | O_TRUNC | O_RDWR, 0644);
		else
			fd = open(parser->red->filename, O_WRONLY | O_TRUNC, 0644);
	}
	return (fd);
}

int	check_aout(char *cmd2)
{
	cmd2 = cmd2 + 1;
	if (ft_strchr(cmd2, '/'))
	{
		if (access((cmd2), F_OK) != 0)
		{
			ft_putstr_fd(cmd2, 2);
			ft_putstr_fd(": No such file or directory\n", 2);
			exit(127);
		}
		if (access((cmd2), X_OK) != 0)
		{
			ft_putstr_fd(cmd2, 2);
			ft_putstr_fd(": Permission denied\n", 2);
			exit(126);
		}
		if (open(cmd2, __O_DIRECTORY) != -1)
		{
			ft_putstr_fd(cmd2, 2);
			ft_putstr_fd(": Is a directory\n", 2);
			exit(126);
		}
		return (3);
	}
	return (1);
}

int	ft_status(int status, bool valid)
{
	static int	_exit;

	if (valid)
		_exit = status;
	return (_exit);
}

int	check_valid(char *split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		if (split[i] == '=')
			return (1);
		if (split[i] == '-')
			return (0);
		i++;
	}
	return (1);
}
