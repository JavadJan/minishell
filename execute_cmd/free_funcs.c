/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_funcs.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:04:50 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:58 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_env_list(t_env_list **env)
{
	t_env_list	*tmp;

	while ((*env))
	{
		tmp = (*env)->next;
		if ((*env)->name)
		{
			free((*env)->name);
			(*env)->name = NULL;
		}
		if ((*env)->val)
		{
			free((*env)->val);
			(*env)->val = NULL;
		}
		free(*env);
		*env = tmp;
	}
}

void	free_env(t_env_s *env_s)
{
	if (!env_s)
		return ;
	free_env_list(&env_s->env);
	free(env_s->last_arg);
	env_s->last_arg = NULL;
}

void	free_ast(t_ast *node)
{
	if (!node)
		return ;
	free_ast(node->left);
	free_ast(node->right);
	if (node->args)
	{
		free_array(node->args);
		node->args = NULL;
	}
	if (node->filename)
	{
		free_array(node->filename);
		node->filename = NULL;
	}
	free(node);
}

void	free_minishell(t_ast **root, t_env_s *env_s, char ***tokens,
		char **input)
{
	free(*input);
	free_array(env_s->append_doc);
	env_s->append_doc = NULL;
	free_ast(*root);
	free_array(*tokens);
	free_func(NULL, NULL, &env_s->last_arg);
	free_env(env_s);
	rl_clear_history();
}
