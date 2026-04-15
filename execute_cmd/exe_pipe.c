/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_pipe.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:37:50 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:45 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// if the left child was pipe it runs recursive, it will run until here
// run recuresively here,
// and both the right and left child will finished here
// then it goes the lower level, right

// before we had this after close
// if (node->left->type == NODE_PIPE)
// 	exit_value = exe_pipe(node->left, env_s);
// else
static int	child_pid_l(t_ast *node, t_env_s *env_s, int (*fd)[2])
{
	int	exit_value;

	dup2((*fd)[1], STDOUT_FILENO);
	close((*fd)[0]);
	close((*fd)[1]);
	exit(exe_ast(&node, env_s));
	return (exit_value);
}

static int	child_pid_r(t_ast *node, t_env_s *env_s, int (*fd)[2])
{
	int	exit_value;

	dup2((*fd)[0], STDIN_FILENO);
	close((*fd)[0]);
	close((*fd)[1]);
	exit_value = exe_ast(&node, env_s);
	return (exit_value);
}

static int	pipe_return_value(pid_t *pid_l, pid_t *pid_r)
{
	int	status_r;

	waitpid(*pid_l, NULL, 0);
	waitpid(*pid_r, &status_r, 0);
	if (WIFEXITED(status_r))
		return (WEXITSTATUS(status_r));
	return (1);
}

int	exe_pipe(t_ast *node, t_env_s *env_s)
{
	int		fd[2];
	pid_t	pid_l;
	pid_t	pid_r;
	int		return_value;

	if (!node || node->type != NODE_PIPE)
		return (-1);
	pipe(fd);
	pid_l = fork();
	if (pid_l == 0)
	{
		exit(child_pid_l(node->left, env_s, &fd));
	}
	pid_r = fork();
	if (pid_r == 0)
	{
		exit(child_pid_r(node->right, env_s, &fd));
	}
	close(fd[0]);
	close(fd[1]);
	return_value = pipe_return_value(&pid_l, &pid_r);
	return (return_value);
}

/*
ls
ls grep .txt
*/