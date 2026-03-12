/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/08 00:56:51 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/26 13:06:04 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	cd_no_dir(int err, char *str)
{
	if (err == -1)
	{
		ft_putstr_fd(str, 2);
		ft_putstr_fd(": Not a directory\n", 2);
	}
}

char	**ft_find_pwd(char *var_name, char **env)
{
	int	i;

	i = 0;
	if (var_name[0] != '$')
		return (NULL);
	var_name = (var_name + 1);
	while (env[i])
	{
		if (!ft_memcmp((var_name), env[i], ft_strlen(var_name)))
			return (&env[i]);
		i++;
	}
	return (NULL);
}

void	pwd_set(t_list **ls_env, char *pwd)
{
	char	buf[4096];
	t_list	*list;

	list = (*ls_env);
	while (list)
	{
		if (!ft_memcmp(pwd, list->data, ft_strlen(pwd)))
			break ;
		list = list->next;
	}
	list->data = ft_strjjoin(pwd, getcwd(buf, 4096));
}

int	cd_access_check(char **command)
{
	char	*tmp;

	if (command[2])
		return (ft_status(1, true), write(2, "cd: too many arguments\n", 24),
			1);
	if (!command[1] || !ft_memcmp("~/", command[1], 3))
		return (0);
	else if (command[1][0] == '~' && command[1][1] != '\0')
	{
		tmp = (command[1] + 2);
		if (access(tmp, F_OK) != 0)
		{
			write(2, " cd: ", 4);
			write(2, ": No such file or directory\n", 29);
			return (1);
		}
		ft_status(0, true);
	}
	else if (command[1][0] != '~' && access(command[1], F_OK) != 0)
	{
		write(2, " cd: ", 4);
		write(2, ": No such file or directory\n", 29);
		return (1);
	}
	return (0);
}

void	ft_cd_command(char **command, t_list **ls_env)
{
	char	*home_path;
	char	**env;

	if (command[1])
	{
		if (ft_status(cd_access_check(command), true))
			return ;
	}
	env = ft_list_to_str((*ls_env));
	pwd_set(ls_env, "OLDPWD=");
	home_path = ft_find_env_value("$HOME", env, 0);
	if (!command[1])
		err(chdir(home_path));
	else if (command[1][0] == '~')
	{
		ft_home_cd(home_path, command);
	}
	else
		cd_no_dir(chdir(command[1]), command[1]);
	pwd_set(ls_env, "PWD");
}
