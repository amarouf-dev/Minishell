/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochemsi <ochemsi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 06:56:06 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/25 21:40:31 by ochemsi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	shell_commands(char **split, t_list *env)
{
	char	*path;
	char	*cmd;
	int		pid;
	char	**envp;
	char	*jn;

	if (!split || !split[0] || !split[0][0])
		return (-2);
	jn = NULL;
	err(pid = fork());
	if (pid == 0)
	{
		sig_chilld();
		if (split[0][0] == '.')
			jn = split[0];
		envp = ft_list_to_str(env);
		cmd = ft_strjoin("/", split[0]);
		path = ft_checkaccess(envp, cmd);
		if (!jn)
			jn = ft_strjoin(path, cmd);
		if (commandcheck(envp, cmd))
			jn = commandcheck(envp, cmd);
		(nf((execve(jn, split, envp)), split[0]), free(jn), exit(1));
	}
	return (pid);
}

void	ft_pwd_command(void)
{
	char	buf[4096];

	printf("%s\n", getcwd(buf, 4096));
	ft_status(0, true);
}

char	*ft_find_env_value(char *var_name, char **env, int *is_invalid)
{
	char	*var;
	int		i;

	i = 0;
	if (var_name[0] != '$')
		return (NULL);
	var_name = (var_name + 1);
	while (env[i])
	{
		var = ft_substr(env[i], 0, ft_super_strlen(env[i], '='));
		if (!ft_strcmp(var_name, var))
			return ((free(var), ft_strchr(env[i], '=') + 1));
		free(var);
		i++;
	}
	return ((*is_invalid) = 1, "1");
}
