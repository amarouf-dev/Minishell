/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/20 18:55:43 by abdellah          #+#    #+#             */
/*   Updated: 2024/11/26 10:30:30 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	dup_in_out(int p[2], int in, int fd, int pipe)
{
	if (pipe == 1)
	{
		if (in != 1 && fd != -1337)
			err(dup2(p[1], 1));
	}
	else
	{
		if (in != 0 && fd != -1337)
			err(dup2(p[0], 0));
	}
}

int	ft_pipe_redirections(t_parser *parser, int p[2], int pipe)
{
	int	fd;
	int	in;

	fd = 1;
	err(in = dup(0));
	while (parser->red)
	{
		err(fd = open_files(parser));
		if (fd == -1337)
		{
			err(dup2(in, 0));
			return (-1337);
		}
		in = ft_redirection(parser->red, fd);
		parser->red = parser->red->next;
	}
	dup_in_out(p, in, fd, pipe);
	close_fd(p);
	return (0);
}

int	ft_first_command(t_parser *parser, t_list **ls_env, int p[2])
{
	int		std_in;
	int		std_out;
	t_cmd	cmd;
	char	*jn;

	std_in = 0;
	std_out = 1;
	err(std_in = dup(0));
	err(std_out = dup(1));
	cmd.envp = ft_list_to_str((*ls_env));
	err(cmd.pid = fork());
	if (cmd.pid == 0)
	{
		if (ft_pipe_redirections(parser, p, 1) == -1337)
			exit(1);
		cmd.cmd1 = parser->command;
		if (ft_buildins(parser->command, ls_env))
			exit(ft_status(1, false));
		cmd.cmd2 = ft_strjoin("/", cmd.cmd1[0]);
		jn = ft_strjoin(ft_checkaccess(cmd.envp, cmd.cmd2), cmd.cmd2);
		if (commandcheck(cmd.envp, cmd.cmd2))
			jn = commandcheck(cmd.envp, cmd.cmd2);
		(nf(execve(jn, cmd.cmd1, cmd.envp), cmd.cmd1[0]), free(jn), exit(1));
	}
	return (ft_close_std(std_in, std_out), cmd.pid);
}

int	ft_all_commands(t_parser *parser, t_list **ls_env, int p[2])
{
	char	*jn;
	t_cmd	cmd;

	cmd.envp = ft_list_to_str((*ls_env));
	err(cmd.pid = fork());
	if (cmd.pid == 0)
	{
		ft_pipe_redirections(parser, p, 1);
		cmd.cmd1 = parser->command;
		if (ft_buildins(parser->command, ls_env))
			exit(ft_status(1, false));
		cmd.cmd2 = ft_strjoin("/", cmd.cmd1[0]);
		jn = ft_strjoin(ft_checkaccess(cmd.envp, cmd.cmd2), cmd.cmd2);
		if (commandcheck(cmd.envp, cmd.cmd2))
			jn = commandcheck(cmd.envp, cmd.cmd2);
		(nf(execve(jn, cmd.cmd1, cmd.envp), cmd.cmd1[0]), exit(1));
	}
	return (cmd.pid);
}

int	ft_last_command(t_parser *parser, t_list **ls_env, int p[2])
{
	char	*jn;
	t_cmd	cmd;

	cmd.envp = ft_list_to_str((*ls_env));
	err(cmd.pid = fork());
	if (cmd.pid == 0)
	{
		ft_pipe_redirections(parser, p, 0);
		cmd.cmd1 = parser->command;
		if (ft_buildins(parser->command, ls_env))
			exit(ft_status(1, false));
		cmd.cmd2 = ft_strjoin("/", cmd.cmd1[0]);
		jn = ft_strjoin(ft_checkaccess(cmd.envp, cmd.cmd2), cmd.cmd2);
		if (commandcheck(cmd.envp, cmd.cmd2))
			jn = commandcheck(cmd.envp, cmd.cmd2);
		nf(execve(jn, cmd.cmd1, cmd.envp), cmd.cmd1[0]);
		(ft_malloc(0, 'f', false), exit(1));
	}
	return (cmd.pid);
}
