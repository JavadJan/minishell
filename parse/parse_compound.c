/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_compound.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:10 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:07 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_ast	*parse_or_cmd(t_ast *left, char ***tokens, t_env_s *env_s)
{
	t_ast	*node;

	(*tokens)++;
	node = creat_ast_node(NULL, NULL, NODE_SEQUENCE_OR);
	if (!node)
		return (NULL);
	node->left = left;
	node->right = parse_pipe_cmd(tokens, env_s);
	left = node;
	return (left);
}

static t_ast	*parse_and_cmd(t_ast *left, char ***tokens, t_env_s *env_s)
{
	t_ast	*node;

	(*tokens)++;
	node = creat_ast_node(NULL, NULL, NODE_SEQUENCE_AND);
	if (!node)
		return (NULL);
	node->left = left;
	node->right = parse_pipe_cmd(tokens, env_s);
	left = node;
	return (left);
}

t_ast	*command_compound(char ***tokens, t_env_s *env_s)
{
	t_ast	*left;

	left = parse_pipe_cmd(tokens, env_s);
	if (!left)
		return (NULL);
	while (1)
	{
		if (*tokens && *(*tokens) && (ft_strncmp(*(*tokens), "&&",
					ft_strlen(*(*tokens))) == 0))
			left = parse_and_cmd(left, tokens, env_s);
		else if (*tokens && *(*tokens) && (ft_strncmp(*(*tokens), "||",
					ft_strlen(*(*tokens))) == 0))
		{
			left = parse_or_cmd(left, tokens, env_s);
		}
		else
			break ;
	}
	return (left);
}

// <compound_cmd> ::= <pipeline> | <compound_cmd> "&&" <pipeline>
//									|<command_cmd> "||" <pipe_line>

// cat input.txt && grep "data" file.txt || echo "no data"