/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 18:03:21 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/23 22:33:14 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigint_handler(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	ft_status(130, true);
}

void	sigint_handler_2(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	ft_status(130, true);
}

void	isharat(void)
{
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	isharat_2(void)
{
	signal(SIGINT, sigint_handler_2);
	signal(SIGQUIT, SIG_IGN);
}
