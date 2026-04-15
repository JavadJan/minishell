/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:57:53 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:05 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_ast	*command(char ***tokens, t_env_s *env_s)
{
	t_ast	*node;
	t_ast	*redir_node;
	t_ast	*right;

	node = NULL;
	if (*tokens && *(*tokens) && ft_strncmp(**tokens, "(", 1) == 0)
		node = subshell(tokens, env_s);
	else
	{
		node = simple_cmd(tokens, env_s);
	}
	if (!node)
		return (NULL);
	while (*tokens && *(*tokens) && is_redirection(**tokens) == 0)
	{
		right = parse_redirection(tokens, env_s);
		if (!right)
			return (NULL);
		redir_node = creat_ast_node(NULL, right->filename, right->type);
		if (!redir_node)
			return (NULL);
		redir_node->left = node;
		node = redir_node;
	}
	return (node);
}

/*
 * <command> ::= < <simplem_command> | <subshell>

// t_ast	*command(char ***tokens, t_env_s *env_s)
// {
// 	t_ast	*node;
// 	t_ast	*redir_node;
// 	t_ast	*right;

// 	if (*tokens && *(*tokens) && ((ft_strncmp(**tokens, "(",
// 					ft_strlen(**tokens)) == 0) && (ft_strlen(**tokens) == 1)))
// 	{
// 		node = subshell(tokens, env_s);
// 	}
// 	else
// 	{
// 		if (*tokens && is_redirection(**tokens) == 0)
// 			node = NULL; // allow for redirection to start
// 		else
// 			node = simple_cmd(tokens, env_s);
// 	}



// 		// node = simple_cmd(tokens, env_s);
// 	while (*tokens && *(*tokens) && is_redirection(**tokens) == 0)
// 	{
// 		right = parse_redirection(tokens, env_s);
// 		redir_node = creat_ast_node(NULL, right->filename, right->type);
// 		if (!redir_node)
// 			return (NULL);
// 		redir_node->left = node;
// 		node = redir_node;
// 	}
// 	return (node);
// }
 */