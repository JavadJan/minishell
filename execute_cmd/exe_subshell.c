/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_subshell.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:01:47 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:55 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	subshell_return_value(int *status)
{
	int	return_value;

	if (WIFEXITED(*status))
	{
		return_value = WEXITSTATUS(*status);
		return (return_value);
	}
	return_value = 1;
	return (return_value);
}

static void	set_exit_status(int *pid_sub, t_env_s *env_s)
{
	int	status;

	waitpid(*pid_sub, &status, 0);
	env_s->exit_status = subshell_return_value(&status);
}

int	exe_subshell(t_ast **root, t_env_s *env_s)
{
	int	pid_sub;
	int	ret;

	ret = 0;
	pid_sub = fork();
	if (pid_sub == -1)
		return (1);
	if (pid_sub == 0)
	{
		if ((*root)->args && (*root)->args[0]
			&& ft_strlen((*root)->args[0]) == 2 && ft_strncmp((*root)->args[0],
				"()", ft_strlen((*root)->args[0])) == 0)
		{
			printf("bash: syntax error near unexpected token `)'\n");
			exit(2);
		}
		else if ((*root)->left)
			ret = exe_ast(&(*root)->left, env_s);
		else if ((*root)->right)
			ret = exe_ast(&(*root)->right, env_s);
		exit(ret);
	}
	set_exit_status(&pid_sub, env_s);
	return (env_s->exit_status);
}
