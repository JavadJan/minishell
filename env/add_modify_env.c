/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_modify_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asemykin <asemykin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 18:41:30 by mkhavari          #+#    #+#             */
/*   Updated: 2025/07/03 15:20:59 by asemykin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	modify_env(t_env_list **env_table, char **key_value)
{
	t_env_list	*temp;

	temp = *env_table;
	while (temp)
	{
		if (temp->name && key_value[0] && (ft_strncmp((temp)->name,
					key_value[0], ft_strlen(key_value[0])) == 0))
		{
			if (key_value[1])
			{
				free((temp)->val);
				(temp)->val = ft_strdup(key_value[1]);
			}
			else
			{
				free((temp)->val);
				temp->val = ft_strdup("");
			}
		}
		temp = (temp)->next;
	}
}

void	*add_env(t_env_list **env_table, char **key_value)
{
	t_env_list	*last;

	last = lst_last((*env_table));
	if (!last)
	{
		free_array(key_value);
		return (NULL);
	}
	last->next = create_node(key_value);
	if (!last->next)
	{
		free_array(key_value);
		return (NULL);
	}
	return (NULL);
}
