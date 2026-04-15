/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   evals_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:27:10 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:28 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_redirection(char *token)
{
	if (token && (ft_strncmp(token, "<<", ft_strlen(token)) == 0
			|| ((ft_strncmp(token, "<", ft_strlen(token)) == 0)
				&& (ft_strlen(token) == 1)) || ft_strncmp(token, ">>",
				ft_strlen(token)) == 0 || (ft_strncmp(token, ">",
					ft_strlen(token)) == 0
				&& (ft_strlen(token) == ft_strlen(token)))))
		return (0);
	return (1);
}

int	is_built_in(char *arg)
{
	if (arg && ((ft_strncmp(arg, "cd", ft_strlen(arg)) == 0) || (ft_strncmp(arg,
					"echo", ft_strlen(arg)) == 0) || (ft_strncmp(arg, "pwd",
					ft_strlen(arg)) == 0) || (ft_strncmp(arg, "exit",
					ft_strlen(arg)) == 0) || (ft_strncmp(arg, "export",
					ft_strlen(arg)) == 0) || (ft_strncmp(arg, "env",
					ft_strlen(arg)) == 0) || (ft_strncmp(arg, "unset",
					ft_strlen(arg)) == 0)))
		return (0);
	return (1);
}
/* ----------created by javad */

// int	validate_export(char **arg)
// {
// 	// printf("1 :%s: 2 :%s:\n", arg[0], arg[1]);
// 	// printf("1 :%s::\n", arg[0], arg[1]);
// 	if(arg[1] && arg[2])
// 	{
// 		printf("IS HERE NOW 4\n");
// 		// write(2, " not a valid identifier\n", 24);
// 		return (0);
// 	}
// 	else if (*arg && (ft_strchr(*arg, '=') == NULL))
// 	{
// 		printf("IS HERE NOW 3\n");
// 		printf("1 :%s:\n", *arg);
// 		// return (printf("bash: export: '%s': not a valid identifier\n", arg));
// 		write(2, " not a valid identifier\n", 24);
// 		// printf(" not a valid identifier\n");
// 		return (1);
// 	}
// 	else if (ft_strchr(*arg, '$') != NULL)
// 	{
// 		printf("IS HERE NOW 2\n");
// 		// return (printf("bash: export: '%s': not a valid identifier\n", arg));
// 		write(2, " not a valid identifier\n", 24);
// 		// printf(" not a valid identifier\n");
// 		return (1);
// 	}
// 	else if (ft_isdigit((*arg)[0]) && *arg)
// 	{
// 		printf("IS HERE NOW 1\n");
// 		// return (printf("bash: export: '%s': not a valid identifier\n", arg));
// 		write(2, " not a valid identifier\n", 24);
// 		// printf(" not a valid identifier\n");
// 		return (1);
// 	}
// 	return (0);
// }

int	is_type_redirection(t_ast *root)
{
	if (root->type == NODE_REDIRECT_IN || (root->type == NODE_REDIRECT_OUT)
		|| (root->type == NODE_REDIRECT_HEREDOC)
		|| (root->type == NODE_REDIRECT_OUT_APPEND))
		return (0);
	return (1);
}

int	is_not_word_and_redir(char *token)
{
	if (ft_strncmp(token, "|", ft_strlen(token)) == 0 || ft_strncmp(token, "||",
			ft_strlen(token)) == 0 || ft_strncmp(token, "&&",
			ft_strlen(token)) == 0 || ft_strncmp(token, "(",
			ft_strlen(token)) == 0 || ft_strncmp(token, ";",
			ft_strlen(token)) == 0 || ft_strncmp(token, ")",
			ft_strlen(token)) == 0)
		return (1);
	return (0);
}

int	is_not_word(char *token)
{
	if (ft_strncmp(token, "|", 1) == 0 || ft_strncmp(token, "||", 2) == 0
		|| ft_strncmp(token, "&&", 2) == 0 || ft_strncmp(token, ";", 1) == 0
		|| ft_strncmp(token, ">", 1) == 0 || ft_strncmp(token, "<", 1) == 0
		|| ft_strncmp(token, ">>", 2) == 0 || ft_strncmp(token, "<<", 2) == 0)
		return (1);
	return (0);
}
