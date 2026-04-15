/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 18:39:51 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:11 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// void	print_indent(int level)
// {
// 	for (int i = 0; i < level; i++)
// 		printf("  ");
// }

// void	print_ast(t_ast *node, int indent)
// {
// 	if (!node)
// 		return ;
// 	for (int i = 0; i < indent; i++)
// 		printf("	"); // indent
// 	if (node)
// 	{
// 		if (node->type == NODE_COMMAND)
// 		{
// 			for (int i = 0; i < indent; i++)
// 				printf("\t"); // match indent
// 			printf("COMMAND: ");
// 			for (int i = 0; node->args && node->args[i]; i++)
// 				printf("   arg %d: %s |", i, node->args[i]);
// 			printf("\n");
// 		}
// 		else if (node->type == NODE_PIPE)
// 		{
// 			printf("PIPE:\n");
// 			print_ast(node->left, indent + 1);
// 			print_ast(node->right, indent + 1);
// 		}
// 		else if (node->type == NODE_SEQUENCE_AND)
// 		{
// 			printf("AND (&&):\n");
// 			print_ast(node->left, indent + 1);
// 			print_ast(node->right, indent + 1);
// 		}
// 		else if (node->type == NODE_SEQUENCE_OR)
// 		{
// 			printf("OR (||):\n");
// 			print_ast(node->left, indent + 1);
// 			print_ast(node->right, indent + 1);
// 		}
// 		else if (node->type == NODE_SEMI)
// 		{
// 			printf("SEQUENCE (;):\n");
// 			print_ast(node->left, indent + 1);
// 			print_ast(node->right, indent + 1);
// 		}
// 		else if (node->type == NODE_SUBSHELL)
// 		{
// 			printf("SUBSHELL:\n");
// 			print_ast(node->right, indent + 1);
// 		}
// 		else if (node->type == NODE_REDIRECT_IN)
// 		{
// 			for (int i = 0; i < indent; i++)
// 				printf("\t"); // match indent
// 			printf("REDIRECT OUT (<): to ");
// 			if (node->filename)
// 			{
// 				for (int i = 0; node->filename[i]; i++)
// 					printf("%s ", node->filename[i]);
// 			}
// 			printf("\n");
// 			print_ast(node->left, indent + 1);
// 			// printf("REDIRECT IN (<): args '%s'\n", node->args[0]);
// 		}
// 		else if (node->type == NODE_REDIRECT_OUT)
// 		{
// 			for (int i = 0; i < indent; i++)
// 				printf("\t"); // match indent
// 			printf("REDIRECT OUT             (>): to ");
// 			if (node->filename)
// 			{
// 				for (int i = 0; node->filename[i]; i++)
// 					printf("%s ", node->filename[i]);
// 			}
// 			printf("\n");
// 			print_ast(node->left, indent + 1);
// 		}
// 		else if (node->type == NODE_REDIRECT_OUT_APPEND)
// 		{
// 			for (int i = 0; i < indent; i++)
// 				printf("\t"); // match indent
// 			printf("REDIRECT OUT (>>): to ");
// 			if (node->filename)
// 			{
// 				for (int i = 0; node->filename[i]; i++)
// 					printf("%s ", node->filename[i]);
// 			}
// 			printf("\n");
// 			print_ast(node->left, indent + 1);
// 		}
// 		else if (node->type == NODE_REDIRECT_HEREDOC)
// 		{
// 			for (int i = 0; i < indent; i++)
// 				printf("\t"); // match indent
// 			printf("REDIRECT OUT (<<): to ");
// 			if (node->filename)
// 			{
// 				for (int i = 0; node->filename[i]; i++)
// 					printf("%s ", node->filename[i]);
// 			}
// 			printf("\n");
// 			print_ast(node->left, indent + 1);
// 		}
// 		else
// 		{
// 			printf("UNKNOWN NODE TYPE: %d\n", node->type);
// 		}
// 	}
// }

// void	print_indent(int level)
// {
// 	for (int i = 0; i < level; i++)
// 		printf("  ");
// }

// void	print_node_label(t_ast *node)
// {
// 	switch (node->type)
// 	{
// 	case NODE_COMMAND:
// 		printf("COMMAND:");
// 		for (int i = 0; node->args && node->args[i]; i++)
// 			printf(" arg[%d]: %s |", i, node->args[i]);
// 		break ;
// 	case NODE_PIPE:
// 		printf("PIPE:");
// 		break ;
// 	case NODE_SEQUENCE_AND:
// 		printf("AND (&&):");
// 		break ;
// 	case NODE_SEQUENCE_OR:
// 		printf("OR (||):");
// 		break ;
// 	case NODE_SEMI:
// 		printf("SEQUENCE (;):");
// 		break ;
// 	case NODE_SUBSHELL:
// 		printf("SUBSHELL:");
// 		break ;
// 	case NODE_REDIRECT_IN:
// 		printf("REDIRECT IN (<): to");
// 		break ;
// 	case NODE_REDIRECT_OUT:
// 		printf("REDIRECT OUT (>): to");
// 		break ;
// 	case NODE_REDIRECT_OUT_APPEND:
// 		printf("REDIRECT APPEND (>>): to");
// 		break ;
// 	case NODE_REDIRECT_HEREDOC:
// 		printf("HEREDOC (<<): to");
// 		break ;
// 	default:
// 		printf("UNKNOWN NODE TYPE: %d", node->type);
// 		break ;
// 	}
// }

// void	print_filename(char **filename)
// {
// 	if (!filename)
// 		return ;
// 	for (int i = 0; filename[i]; i++)
// 		printf(" %s", filename[i]);
// }

// void	print_ast(t_ast *node, int indent)
// {
// 	if (!node)
// 		return ;
// 	print_indent(indent);
// 	print_node_label(node);
// 	if (node->type >= NODE_REDIRECT_IN && node->type <= NODE_REDIRECT_HEREDOC)
// 	{
// 		print_filename(node->filename);
// 	}
// 	printf("\n");
// 	if (node->left)
// 		print_ast(node->left, indent + 1);
// 	if (node->right && node->type != NODE_SUBSHELL)
// 		print_ast(node->right, indent + 1);
// }

int	process_all_heredocs(t_ast **node, t_env_s *env_s)
{
	int	status;
	int	i;

	status = 0;
	i = 0;
	if (!(*node))
		return (0);
	if ((*node)->type == NODE_REDIRECT_HEREDOC)
	{
		while ((*node)->filename && (*node)->filename[i])
		{
			i++;
		}
		if (i <= 2)
		{
			(*node)->filename = open_new_promt(env_s, (*node)->filename);
			if (!(*node)->filename && env_s->exit_status == 130)
				return (130);
		}
	}
	status = process_all_heredocs(&(*node)->left, env_s);
	if (status == 130)
		return (130);
	status = process_all_heredocs(&(*node)->right, env_s);
	return (status);
}

t_ast	*parse(char **tokens, t_env_s *env_s)
{
	t_ast	*root;
	int		state;

	if (validate_seq(tokens, env_s) == NULL)
	{
		env_s->exit_status = 2;
		return (NULL);
	}
	root = parse_cmd_line(&tokens, env_s);
	if (!root)
		return (NULL);
	state = process_all_heredocs(&root, env_s);
	if (state == 130)
	{
		env_s->exit_status = 130;
		return (NULL);
	}
	return (root);
}

/*
	// printf("test\n");
	// t_ast	*root_copy;
	// root_copy = root;
	// if (root_copy)
	// 	print_ast(root_copy, 0);
	// printf("----------------------------------\n\n");
	// i = 0;
	// while ((tokens)[i])
	// 	printf("rest of tokens: %s\n", (tokens)[i++]);
*/