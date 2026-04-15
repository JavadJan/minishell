/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:21:08 by asemykin          #+#    #+#             */
/*   Updated: 2025/07/03 21:48:10 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_env_list	*lst_last(t_env_list *env_list)
{
	t_env_list	*temp;

	if (!env_list)
		return (NULL);
	temp = env_list;
	while (temp->next)
		temp = temp->next;
	return (temp);
}

t_env_list	*init_env(char **environ)
{
	int			i;
	t_env_list	*env_table;
	t_env_list	*last;
	char		**key_value;

	i = 0;
	env_table = NULL;
	while (environ[i])
	{
		key_value = ft_split(environ[i], '=');
		if (env_table == NULL)
			env_table = create_node(key_value);
		else
		{
			last = lst_last(env_table);
			last->next = create_node(key_value);
		}
		free_array(key_value);
		i++;
	}
	return (env_table);
}
