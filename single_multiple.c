/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_multiple.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 16:24:54 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 10:29:57 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_close_std(int std_in, int std_out)
{
	(err(dup2(std_out, 1)), err(close(std_out)));
	(err(dup2(std_in, 0)), err(close(std_in)));
}

int	ft_single_command(t_parser *parser, t_list **ls_env)
{
	int	fd;
	int	std_in;
	int	std_out;
	int	pid;

	fd = 1;
	std_in = 0;
	std_out = 1;
	err(std_in = dup(0));
	err(std_out = dup(1));
	while (parser->red)
	{
		err(fd = open_files(parser));
		if (fd == -1337)
			return (-2);
		ft_redirection(parser->red, fd);
		parser->red = parser->red->next;
	}
	if (ft_buildins(parser->command, ls_env))
		return (ft_close_std(std_in, std_out), -2);
	else
		pid = shell_commands(parser->command, (*ls_env));
	return (ft_close_std(std_in, std_out), pid);
}

void	multiple_commands_cleaner(int p[2], int std_out, int std_in)
{
	close_fd(p);
	ft_close_std(std_in, std_out);
}

int	ft_multiple_commands(t_parser *parser, t_list **ls_env)
{
	int	pid;
	int	input;
	int	p[2];

	err((*ls_env)->std_in = dup(0));
	err((*ls_env)->std_out = dup(1));
	err(pipe(p));
	pid = ft_first_command(parser, ls_env, p);
	err(close(p[1]));
	parser = parser->next;
	input = p[0];
	if (ft_parsersize(parser) > 1)
	{
		while (parser->next)
		{
			(err(dup2(input, 0)), err(close(input)), err(pipe(p)));
			pid = ft_all_commands(parser, ls_env, p);
			input = p[0];
			close(p[1]);
			parser = parser->next;
		}
	}
	pid = ft_last_command(parser, ls_env, p);
	return (multiple_commands_cleaner(p, (*ls_env)->std_out, (*ls_env)->std_in),
		pid);
}

void	ft_command_check(t_parser *parser, t_list **ls_env)
{
	int	status;
	int	pid;

	if (ft_parsersize(parser) == 1)
		pid = ft_single_command(parser, ls_env);
	else
		pid = ft_multiple_commands(parser, ls_env);
	if (pid == -2)
		return ;
	waitpid(pid, &status, 0);
	ft_exitstatus(status);
	while (wait(NULL) > 0)
		;
}
