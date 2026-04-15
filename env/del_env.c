/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   del_env.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asemykin <asemykin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:21:05 by asemykin          #+#    #+#             */
/*   Updated: 2025/07/03 15:21:06 by asemykin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_env_node(t_env_list *node)
{
	if (!node)
		return ;
	free(node->name);
	free(node->val);
	free(node);
}

static void	remove_first_match_env(t_env_list **curr, t_env_list **env_table,
		int *i, char **args)
{
	*curr = *env_table;
	*i = 1;
	while (args[*i])
	{
		if (*curr && ft_strncmp((*curr)->name, args[*i],
				ft_strlen(args[*i])) == 0)
		{
			*env_table = (*curr)->next;
			free_env_node(*curr);
		}
		(*i)++;
	}
	*curr = *env_table;
}

int	del_env(t_env_list **env_table, char **args)
{
	t_env_list	*remove;
	t_env_list	*curr;
	int			i;

	remove_first_match_env(&curr, env_table, &i, args);
	while (curr && curr->next)
	{
		i = 1;
		while (args[i])
		{
			if (ft_strncmp(curr->next->name, args[i], ft_strlen(args[i])) == 0)
			{
				remove = curr->next;
				curr->next = curr->next->next;
				free_env_node(remove);
				return (0);
			}
			i++;
		}
		curr = curr->next;
	}
	return (0);
}
