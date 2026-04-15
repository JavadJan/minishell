/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:59:24 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:17 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_ast	*red_node(t_ast *redir_node, t_ast *base_cmd)
{
	t_ast	*last;

	last = redir_node;
	while (last->left)
		last = last->left;
	last->left = base_cmd;
	return (redir_node);
}

static int	get_red(char ***tokens, t_env_s *env_s, t_ast **redir_node)
{
	t_ast	*redir;
	t_ast	*temp;

	redir = NULL;
	redir = parse_redirection(tokens, env_s);
	if (!redir)
		return (-1);
	if (*redir_node)
	{
		if ((*redir_node)->type == NODE_REDIRECT_HEREDOC)
		{
			temp = *redir_node;
			temp = ft_astlast(temp);
			temp->left = redir;
		}
		else
		{
			redir->left = *redir_node;
			*redir_node = redir;
		}
	}
	else
		*redir_node = redir;
	return (0);
}

static int	helper_get_(char ***tokens, t_env_s *env_s, char ***args,
		t_ast **redir_node)
{
	int	i;

	i = 0;
	while (**tokens && ft_strncmp(**tokens, "\n", 1) != 0)
	{
		if (is_redirection(**tokens) == 0)
		{
			if (get_red(tokens, env_s, redir_node) == -1)
			{
				free_array(*args);
				*args = NULL;
				return (-1);
			}
		}
		else if (!is_symbol_token(**tokens))
		{
			(*args)[i++] = ft_strdup(**tokens);
			(*tokens)++;
		}
		else
			break ;
	}
	(*args)[i] = NULL;
	return (0);
}

void	init_mem(char ***args)
{
	int	i;

	i = 0;
	while (i < 1024)
	{
		(*args)[i] = 0;
		i++;
	}
}

t_ast	*simple_cmd(char ***tokens, t_env_s *env_s)
{
	t_ast	*base_cmd;
	t_ast	*redir_node;
	char	**args;

	base_cmd = NULL;
	redir_node = NULL;
	args = malloc(sizeof(char *) * 1024);
	if (!args)
		return (NULL);
	init_mem(&args);
	if (helper_get_(tokens, env_s, &args, &redir_node) == -1)
	{
		free_func(&env_s->append_doc, &args, NULL);
		return (NULL);
	}
	base_cmd = creat_ast_node(args, NULL, NODE_COMMAND);
	if (!base_cmd)
	{
		free_func(&env_s->append_doc, &args, NULL);
		return (NULL);
	}
	if (redir_node)
		return (red_node(redir_node, base_cmd));
	return (base_cmd);
}

/*
	* how detect $var and assigning value, in exceute stage use $VAR
	* cat input.txt | grep -i "error" | sort | uniq -c > output.txt;
	* ..............^.................^......^.........^...........^

	* you should put it inside () because [] has upper priority that

*/
/*
//t_ast	*ft_astlast(t_ast *ast)
//{
//	if (ast == NULL)
//		return (ast);
//	while (ast->left != NULL)
//	{
//		ast = ast->left;
//	}
//	return (ast);
//}
//void	ft_astadd_left(t_ast **ast, t_ast *new)
//{
//	t_ast	*temp;

//	if (ast)
//	{
//		if (*ast == NULL)
//		{
//			*ast = new;
//		}
//		else
//		{
//			temp = ft_astlast(*ast);
//			temp->left = new;
//		}
//	}
//}
*/