/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/24 20:09:26 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/25 10:13:11 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exit_command(char **command)
{
	int	status;
	int	i;

	status = 0;
	i = 0;
	if (command[1])
	{
		if (command[2])
		{
			ft_putstr_fd("exit: too many arguments\n", 2);
			(ft_malloc(0, 'f', true), exit(1));
		}
		if (command[1][0] == '-' || command[1][0] == '+')
			i++;
		if (!ft_isdigit(command[1][i]))
		{
			ft_putstr_fd("exit: ", 2);
			ft_putstr_fd(command[1], 2);
			ft_putstr_fd(": numeric argument required\n", 2);
			(ft_malloc(0, 'f', true), exit(2));
		}
		i++;
		status = ft_atoi(command[1]);
	}
	(ft_malloc(0, 'f', true), exit(status));
}

int	ft_buildins(char **command, t_list **ls_env)
{
	if (!command || !command[0])
		return (0);
	if (!ft_memcmp(command[0], "pwd", 4))
		return (ft_pwd_command(), 1);
	else if (!ft_memcmp(command[0], "cd", 3))
		return (ft_cd_command(command, ls_env), 1);
	else if (!ft_memcmp(command[0], "echo", 5))
		return (ft_echo_command(command), 1);
	else if (!ft_memcmp(command[0], "env", 4))
		return (ft_env_command(*ls_env), 1);
	else if (!ft_memcmp(command[0], "unset", 6))
		return (ft_unset(command, ls_env), 1);
	else if (!ft_memcmp(command[0], "export", 7))
		return (ft_export(command, ls_env), 1);
	else if (!ft_memcmp(command[0], "exit", 5))
		return (ft_exit_command(command), 1);
	else
		return (0);
}

void	minishell(t_list *ls_env)
{
	t_lexer		*lexer;
	t_parser	*parser;
	char		*prompt;
	char		*rd_history;

	prompt = "Minishell> ";
	isharat();
	rd_history = readline(prompt);
	while (rd_history)
	{
		if (rd_history[0])
		{
			lexer = NULL;
			parser = NULL;
			process_input(&lexer, &parser, rd_history, &ls_env);
		}
		isharat();
		rd_history = readline(prompt);
	}
	ft_malloc(0, 'f', true);
	write(1, "exit\n", 5);
	rl_clear_history();
	exit(0);
}

int	main(int ac, char **av, char **env)
{
	(void)av;
	if (ac == 1)
		minishell(fill_envp(env));
	exit(0);
}
