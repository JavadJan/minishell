/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:32:40 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:32 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_array(char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return ;
	while (arr[i])
	{
		free(arr[i]);
		arr[i] = NULL;
		i++;
	}
	free(arr);
}

t_ast	*creat_ast_node(char **args, char **filename, t_node_type type)
{
	t_ast	*node;

	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->left = NULL;
	node->right = NULL;
	node->filename = filename;
	node->args = args;
	node->type = type;
	return (node);
}

int	exist_in_env(t_env_list *temp_env, char **key_val)
{
	while (temp_env)
	{
		if (key_val[0] && temp_env->name && ft_strncmp(temp_env->name,
				key_val[0], ft_strlen(temp_env->name)) == 0
			&& ft_strlen(key_val[0]) == ft_strlen(temp_env->name))
		{
			return (0);
		}
		temp_env = temp_env->next;
	}
	return (1);
}

int	error_export(char *arg, t_env_s *env_s, char **args)
{
	add_last_arg(args, env_s);
	return (printf("bash: export: '%s': not a valid identifier\n", arg));
}
