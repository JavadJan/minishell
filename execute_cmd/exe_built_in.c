/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_built_in.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:37:31 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:41 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_pwd(void)
{
	char	*cwd;
	int		pid_pwd;

	pid_pwd = fork();
	if (pid_pwd == -1)
		return (1);
	if (pid_pwd == 0)
	{
		cwd = getcwd(NULL, 0);
		if (!cwd)
		{
			free(cwd);
			return (1);
		}
		printf("%s\n", cwd);
		free(cwd);
		exit(1);
	}
	waitpid(pid_pwd, NULL, 0);
	return (0);
}

int	ft_export(char **args, t_env_s *env_s)
{
	t_env_list	*temp;

	temp = env_s->env;
	if (args[1] == NULL)
	{
		while (temp)
		{
			printf("declare -x %s=%s\n", temp->name, temp->val);
			temp = temp->next;
		}
	}
	else if (validate_export(args) != 0)
		return (1);
	else
	{
		if (update_env(env_s, args) != 0)
			return (1);
	}
	return (0);
}

int	ft_env(t_env_list *env_table)
{
	t_env_list	*envp;

	envp = env_table;
	while (envp)
	{
		printf("%s=%s\n", envp->name, envp->val);
		envp = envp->next;
	}
	return (0);
}

static int	no_command_found(char **args, t_env_s *env_s)
{
	write(2, " command not found\n", 19);
	add_last_arg(args, env_s);
	env_s->exit_status = 127;
	strerror(127);
	return (127);
}

int	exe_built_in(char **args, t_env_s *env_s)
{
	int	state;

	state = 0;
	if (args[0])
	{
		if (ft_strncmp(args[0], "cd", ft_strlen(args[0])) == 0)
			state = (ft_exe_cd(args, &(env_s->env)));
		else if (ft_strncmp(args[0], "pwd", ft_strlen(args[0])) == 0)
			state = (ft_pwd());
		else if (ft_strncmp(args[0], "echo", ft_strlen(args[0])) == 0)
			state = (ft_echo(args, env_s));
		else if (ft_strncmp(args[0], "exit", ft_strlen(args[0])) == 0)
			state = ft_exit(args, env_s);
		else if (ft_strncmp(args[0], "export", ft_strlen(args[0])) == 0)
			state = ft_export(args, env_s);
		else if (ft_strncmp(args[0], "unset", ft_strlen(args[0])) == 0)
			state = (del_env(&(env_s->env), args));
		else if (ft_strncmp(args[0], "env", ft_strlen(args[0])) == 0)
			state = (ft_env(env_s->env));
		else
			state = no_command_found(args, env_s);
	}
	return (state);
}
