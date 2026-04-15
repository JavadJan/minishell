/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_redirections_3.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:40:54 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:48 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_ast	*ft_astlast(t_ast *ast)
{
	if (ast == NULL)
		return (ast);
	while (ast->left != NULL)
	{
		ast = ast->left;
	}
	return (ast);
}

void	ft_astadd_left(t_ast **ast, t_ast *new)
{
	t_ast	*temp;

	temp = *ast;
	if (*ast == NULL)
	{
		*ast = new;
		return ;
	}
	*ast = new;
	new->left = temp;
}

t_ast	*list_redirects(t_ast *root, t_env_s *env_s)
{
	t_ast	*list;
	t_ast	*new_node;

	list = NULL;
	while (root && (root->type == NODE_REDIRECT_OUT
			|| root->type == NODE_REDIRECT_OUT_APPEND))
	{
		new_node = creat_ast_node(NULL, NULL, -1);
		if (!new_node)
			return (NULL);
		*new_node = *root;
		new_node->left = NULL;
		convert_env_sdquotes_free(new_node->filename, env_s);
		ft_astadd_left(&list, new_node);
		root = root->left;
	}
	return (list);
}

void	free_list(t_ast *lst)
{
	t_ast	*temp;

	while (lst)
	{
		temp = lst;
		lst = lst->left;
		free(temp);
	}
}
