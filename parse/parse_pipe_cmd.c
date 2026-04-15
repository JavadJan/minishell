/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_pipe_cmd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:20 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:12 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_ast	*parse_pipe_cmd(char ***tokens, t_env_s *env_s)
{
	t_ast	*node;
	t_ast	*left;
	t_ast	*right;

	left = command(tokens, env_s);
	if (!left)
		return (NULL);
	while (*tokens && *(*tokens) && (ft_strncmp(*(*tokens), "|", 1) == 0)
		&& ft_strncmp(*(*tokens), "||", 2) != 0)
	{
		node = creat_ast_node(NULL, NULL, NODE_PIPE);
		if (!node)
			return (NULL);
		(*tokens)++;
		right = command(tokens, env_s);
		if (!right)
			return (NULL);
		node->left = left;
		node->right = right;
		left = node;
	}
	return (left);
}

/*
 * <pipeline> ::= <command> | <pipline> "|" <command>
			PIPE
			/	\
			PIPE	sort
		/    \
	echo    grep echo | grep | sort

	* <command> ::= <simple_command> | <subshell>
	* <simple_command> ::= <words> | <word> "</>>/<</<" filename


	if (*tokens && *(*tokens) && ft_strncmp(**tokens, "|", 1) == 0
		&& ft_strncmp(**tokens, "||", 2) != 0)
	{
		(*tokens)++;  // Skip "|"
		node = malloc(sizeof(t_ast));
		if (!node)
			return (NULL);

		node->type = NODE_PIPE;
		node->left = left;
		node->right = parse_pipe_cmd(tokens);
			// Recursively parse the right side
		return (node);
	}


			PIPE
		/    \
	echo    PIPE
			/	\
		grep	sort


					>
				/		\
				>			file1.txt
			/		\
	echo hello   file1.txt


		*/

// while (is_redirection(**tokens) == 0)
//{
//	node_redir = malloc(sizeof(t_ast));
//	if (!node_redir)
//		return (NULL);
//	//right = parse_redirection(tokens); // left
//	//node_redir->type = right->type;    //
//	//// right->type = 0;
//	//node_redir->filename = right->filename;
//	//node_redir->left = left; // swap node_redir->left
//	//	//&& left and node_redir as root/parent
//	//left = node_redir;
//	// (*tokens)++;
//	// if (is_redirection(**tokens) == 0)
//	// {
//	// 	right = parse_redirection(tokens);
//	// }
//	// * insdie to read file untill it hase the i ==
//	// type and (i + 1) go to the file name
//	node_redir = parse_redirection(tokens); // this parses one redirection
//	node_redir->left = left;
//	left = node_redir;
//}