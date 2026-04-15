/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_ast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:37:25 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:37 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	exe_and(t_ast **root, t_env_s *env_s)
{
	env_s->exit_status = exe_ast(&(*root)->left, env_s);
	if (env_s->exit_status == 0)
		env_s->exit_status = (exe_ast(&(*root)->right, env_s));
}

static void	exe_or(t_ast **root, t_env_s *env_s)
{
	env_s->exit_status = exe_ast(&(*root)->left, env_s);
	if (env_s->exit_status != 0)
		env_s->exit_status = (exe_ast(&(*root)->right, env_s));
}

static void	exe_semi(t_ast **root, t_env_s *env_s)
{
	exe_ast(&(*root)->left, env_s);
	env_s->exit_status = (exe_ast(&(*root)->right, env_s));
}

int	exe_ast(t_ast **root, t_env_s *env_s)
{
	if ((*root))
	{
		if ((*root)->type == NODE_COMMAND)
		{
			if ((*root)->args == NULL || (*root)->args[0] == NULL)
			{
				env_s->exit_status = 0;
				return (0);
			}
			env_s->exit_status = (exe_simple_cmd(*root, env_s));
		}
		else if ((*root)->type == NODE_SEQUENCE_AND)
			exe_and(root, env_s);
		else if ((*root)->type == NODE_SEQUENCE_OR)
			exe_or(root, env_s);
		else if ((*root)->type == NODE_PIPE)
			env_s->exit_status = (exe_pipe(*root, env_s));
		else if ((*root)->type == NODE_SUBSHELL)
			env_s->exit_status = (exe_subshell(root, env_s));
		else if ((*root)->type == NODE_SEMI)
			exe_semi(root, env_s);
		else if (is_type_redirection(*root) == 0)
			env_s->exit_status = (exe_redirections(*root, env_s));
	}
	return (env_s->exit_status);
}
