/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd2.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/26 13:06:28 by ochemsi           #+#    #+#             */
/*   Updated: 2024/11/26 13:11:21 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_home_cd(char *home_path, char **command)
{
	if (command[1][0] == '~' && command[1][1] == '/')
	{
		home_path = ft_strjjoin(home_path, ft_strchr(command[1], '/'));
		(cd_no_dir(chdir(home_path), home_path));
	}
	else if (command[1][0] == '~' && command[1][1] == '\0')
		cd_no_dir(chdir(home_path), home_path);
	else
	{
		home_path = (command[1]);
		cd_no_dir(chdir(home_path), home_path);
	}
}

int	fl_check(t_parser *parser)
{
	if (!parser->red->filename[0])
	{
		ft_status(1, true);
		ft_putstr_fd(": No such file or directory\n", 2);
		return (-1337);
	}
	return (0);
}
