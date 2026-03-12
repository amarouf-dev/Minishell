/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lincked_list_clear.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amarouf <amarouf@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 02:43:29 by amarouf           #+#    #+#             */
/*   Updated: 2024/11/23 16:20:36 by amarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**ft_list_to_str(t_list *env)
{
	int		i;
	char	**envp;

	i = 0;
	envp = ft_malloc(sizeof(char *) * (ft_lstsize(env) + 1), 'a', false);
	while (env)
	{
		envp[i] = env->data;
		i++;
		env = env->next;
	}
	envp[i] = NULL;
	return (envp);
}

void	ft_lstdelone(t_list *lst)
{
	if (lst)
		(free(lst->data), free(lst));
}

void	ft_lstclear(t_list **lst)
{
	t_list	*p;

	if (!lst)
		return ;
	while ((*lst) != NULL)
	{
		p = (*lst)->next;
		ft_lstdelone((*lst));
		(*lst) = p;
	}
}

t_list	*ft_lsttnew(char *content, int index)
{
	t_list	*node;
	char	*var;

	var = ft_strrdup(content);
	if (!var)
		(ft_malloc(0, 'f', true), exit(1));
	node = (t_list *)ft_malloc(sizeof(t_list), 'a', false);
	if (node == NULL)
		(ft_malloc(0, 'f', true), exit(1));
	node->data = var;
	node->index = index;
	node->next = NULL;
	return (node);
}
