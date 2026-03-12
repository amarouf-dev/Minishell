/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_child.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/23 22:32:55 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/25 10:15:00 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigchild_handler(int sig)
{
	(void)sig;
	write(1, "\n", 1);
}

void	sig_chilld(void)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, sigchild_handler);
}
