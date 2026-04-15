/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_node.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asemykin <asemykin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:20:52 by asemykin          #+#    #+#             */
/*   Updated: 2025/07/03 15:21:04 by asemykin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	init_values(t_env_list **node, char ***key_value)
{
	*node = malloc(sizeof(t_env_list));
	if (!*node)
		return (1);
	(*node)->name = ft_strdup((*key_value)[0]);
	if (!(*node)->name)
	{
		free(*node);
		return (1);
	}
	return (0);
}

static int	check_return_value(t_env_list **node)
{
	if (!(*node)->val)
	{
		free((*node)->name);
		free(*node);
		return (1);
	}
	(*node)->next = NULL;
	return (0);
}

static char	*set_value(char **key_value)
{
	char	*joined_val;
	char	*tmp;
	int		i;

	i = 2;
	joined_val = ft_strdup(key_value[1]);
	if (!joined_val)
		return (NULL);
	while (key_value[i])
	{
		tmp = ft_strjoin(joined_val, "=");
		if (!tmp)
		{
			free(joined_val);
			return (NULL);
		}
		free(joined_val);
		joined_val = ft_strjoin(tmp, key_value[i]);
		free(tmp);
		if (!joined_val)
			return (NULL);
		i++;
	}
	return (joined_val);
}

t_env_list	*create_node(char **key_value)
{
	t_env_list	*node;

	if (init_values(&node, &key_value))
		return (NULL);
	if (key_value[1])
	{
		node->val = set_value(key_value);
		if (!node->val)
			return (NULL);
	}
	else
	{
		node->val = ft_strdup("");
		if (!node->val)
			return (NULL);
	}
	if (check_return_value(&node))
		return (NULL);
	else
		return (node);
}
