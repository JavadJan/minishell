/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:38:10 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:54 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_execute(t_ast *root, t_env_list **env_table)
{
	if (!root)
		return (1);
	if (root)
	{
		if (root->type == NODE_COMMAND)
			exe_simple_cmd(root, env_table);
		else if (root->type == NODE_REDIRECT_OUT)
		{
			printf("this is redirections");
		}
		else if (root->type == NODE_REDIRECT_IN)
		{
			printf("this is redirections");
		}
		else if (root->type == NODE_REDIRECT_OUT_APPEND)
		{
			printf("this is redirections");
		}
		else if (root->type == NODE_REDIRECT_HEREDOC)
		{
			printf("this is redirections");
		}
	}
	return (0);
}
