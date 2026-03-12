/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 09:08:51 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 09:08:19 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*commandcheck(char **envp, char *cmd2)
{
	int	flag;

	flag = 1;
	if (check_aout(cmd2) == 3)
		return (cmd2 + 1);
	flag = ft_checkslash(cmd2, flag);
	if ((ft_checkaccess(envp, cmd2) == NULL) && cmd2[0] && flag)
	{
		cmd2 = cmd2 + 1;
		write(2, cmd2, ft_strlen(cmd2));
		write(2, ": command not found\n", 20);
		exit(127);
	}
	return (NULL);
}

char	*ft_findpath(char **envp)
{
	int	i;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strnstr(envp[i], "PATH", 4) != NULL)
			return ((envp[i] + 5));
		i++;
	}
	return (NULL);
}

char	*ft_checkaccess(char **env, char *cmd)
{
	int		i;
	char	**allpaths;
	char	*path;

	i = 0;
	allpaths = ft_split(ft_findpath(env), ':');
	if (allpaths == NULL)
		exit(1);
	while (allpaths[i] != NULL)
	{
		path = ft_strjoin(allpaths[i], cmd);
		if (access(path, F_OK) == 0)
		{
			if (access(path, X_OK) == 0)
			{
				free(path);
				path = ft_strrdup(allpaths[i]);
				return (free_strings(allpaths), path);
			}
		}
		free(path);
		i++;
	}
	free_strings(allpaths);
	return (NULL);
}

t_list	*mini_env(void)
{
	t_list	*lst;
	char	buf[4096];
	char	*tmp;

	lst = NULL;
	if (!getcwd(buf, 4096))
		(ft_malloc(0, 'f', true), exit(1));
	tmp = ft_strjoin("PWD=", buf);
	ft_lstadd_back(&lst, ft_lsttnew(tmp, 0));
	free(tmp);
	ft_lstadd_back(&lst, ft_lsttnew("SHLVL=1", 0));
	ft_lstadd_back(&lst, ft_lsttnew("_=/usr/bin/env", 0));
	ft_lstadd_back(&lst, ft_lsttnew("PATH=/usr/local/bin:/usr/bin:/bin", 1));
	return (lst);
}

t_list	*fill_envp(char **env)
{
	int		i;
	t_list	*lst;

	lst = NULL;
	i = -1;
	if (!env[0])
		lst = mini_env();
	else
	{
		while (env[++i])
			ft_lstadd_back(&lst, ft_lsttnew(env[i], 0));
	}
	return (lst);
}
