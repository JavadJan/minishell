/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_simple_cmd_2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:44:05 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:50 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	waitpid_and_return_value(t_ast *node, t_env_s *env_s, int *pid1,
		char *path)
{
	int	status;

	waitpid(*pid1, &status, 0);
	free(path);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		env_s->exit_status = 130;
		add_last_arg(node->args, env_s);
		return (130);
	}
	if (WTERMSIG(status) == SIGQUIT)
	{
		write(2, "Quit (core dumped)\n", 20);
		return (129);
	}
	else if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

static void	simple_cmd_child(t_ast *node, t_env_s *env_s, char *path)
{
	char	**envp;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	envp = build_envp(env_s->env);
	add_last_arg(node->args, env_s);
	execve(path, node->args, envp);
	free_array(envp);
	free(path);
	perror("failed to execute command");
}

static int	prepare_for_exetuable_check(t_ast *node, t_env_s *env_s,
		char **path)
{
	int	check_dir;

	convert_env_sdquotes_free(node->args, env_s);
	check_dir = check_directorys(node);
	if (check_dir != 0)
		return (check_dir);
	if (!node || !node->args || !node->args[0])
		return (1);
	if (is_built_in(node->args[0]) == 0)
	{
		add_last_arg(node->args, env_s);
		env_s->exit_status = exe_built_in(node->args, env_s);
		return (-2);
	}
	*path = executable(node->args[0], env_s);
	if (!*path)
	{
		add_last_arg(node->args, env_s);
		write(2, " command not found\n", 19);
		strerror(127);
		return (127);
	}
	return (0);
}

int	exe_simple_cmd(t_ast *node, t_env_s *env_s)
{
	int		pid1;
	char	*path;
	int		return_v;
	int		check_value;

	check_value = prepare_for_exetuable_check(node, env_s, &path);
	if (check_value == -2)
		return (env_s->exit_status);
	if (check_value != 0)
		return (check_value);
	pid1 = fork();
	if (pid1 < 0)
	{
		perror("failed to execute command");
		env_s->exit_status = 1;
		return (env_s->exit_status);
	}
	if (pid1 == 0)
	{
		simple_cmd_child(node, env_s, path);
		exit(EXIT_FAILURE);
	}
	return_v = waitpid_and_return_value(node, env_s, &pid1, path);
	return (return_v);
}
