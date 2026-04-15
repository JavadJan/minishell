/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cmd_line.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:00 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:06 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_ast	*parse_cmd_line(char ***tokens, t_env_s *env_s)
{
	t_ast	*left;
	t_ast	*node;

	left = command_compound(tokens, env_s);
	if (!left)
		return (NULL);
	while ((*tokens && *(*tokens) && ((ft_strncmp(**tokens, ";",
						ft_strlen(**tokens)) == 0))
			&& (ft_strlen(**tokens) == 1)) || ((*tokens && *(*tokens)
				&& ((ft_strncmp(**tokens, "\n", ft_strlen(**tokens)) == 0))
				&& (ft_strlen(**tokens) == 1))))
	{
		(*tokens)++;
		node = creat_ast_node(NULL, NULL, NODE_SEMI);
		if (!node)
			return (NULL);
		if (*tokens)
			node->right = parse_cmd_line(tokens, env_s);
		node->left = left;
		left = node;
	}
	return (left);
}

/*

 || ((*tokens && *(*tokens)
				&& ((ft_strncmp(**tokens, "\n", 1) == 0))
				&& (ft_strlen(**tokens) == 1)))

*/
// t_ast	*parse_cmd_line(char ***tokens, t_env_s *env_s)
//{
//	t_ast	*left;
//	t_ast	*node;

//	left = command_compound(tokens, env_s);
//	if (!left)
//		return (NULL);
//	while (*tokens && *(*tokens) && ((ft_strncmp(**tokens, ";", 1) == 0)
//			&& (ft_strlen(**tokens) == 1)))
//	{
//		(*tokens)++; // skip ;
//		//node = malloc(sizeof(t_ast));
//		node = creat_ast_node(NULL, NULL, NODE_SEMI);
//		if (!node)
//			return (NULL);
//		//node->type = NODE_SEMI;
//		if (*tokens)
//		{
//			node->right = parse_cmd_line(tokens, env_s);
//		}
//		node->left = left;
//		left = node;
//	}
//	return (left);
//}

// echo "Final Output:" && cat final_output.txt ; echo "Final Output:"
//&& cat final_output.txt

/*

if	(is_redirection(**tokens))
{
	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->right = parse_redirection(tokens);
	node->type = node->right->type;
	node->right->type = 0;
	node->left = left;
	left = node;
}
if (!*tokens || !tokens || !(**tokens))
	return (left);
return (left);


*/