/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_fill_tokens.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:08:32 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:30 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ss_qoutes(char *input, char **tokens)
{
	int	i;

	i = 1;
	while (input[i] && input[i] != '\'')
		i++;
	i++;
	*tokens = malloc(i + 1);
	if (!(*tokens))
		return (0);
	ft_strlcpy(*tokens, input, i + 1);
	return (i);
}

int	dd_qoutes(char *input, char **tokens)
{
	int	i;

	i = 1;
	while (input[i] && input[i] != '"')
		i++;
	i++;
	*tokens = malloc(i + 1);
	if (!(*tokens))
		return (0);
	ft_strlcpy(*tokens, input, i + 1);
	return (i);
}

static int	v_len(char *arg)
{
	int	i;

	i = 0;
	while (arg[i] && (ft_isalnum(arg[i]) || arg[i] == '_'))
		i++;
	return (i);
}

char	*get_env(t_env_list *env_tbl, char *var_name)
{
	int		i;
	char	*str_env;
	int		var_len;

	var_len = v_len(var_name);
	while (env_tbl)
	{
		if (ft_strncmp(&var_name[0], env_tbl->name, var_len) == 0
			&& (int)ft_strlen(env_tbl->name) == var_len)
		{
			str_env = malloc(ft_strlen(env_tbl->val) + 1);
			i = 0;
			while (env_tbl->val && env_tbl->val[i])
			{
				str_env[i] = env_tbl->val[i];
				i++;
			}
			str_env[i] = '\0';
			return (str_env);
		}
		env_tbl = env_tbl->next;
	}
	str_env = malloc(1);
	str_env[0] = '\0';
	return (str_env);
}

char	*get_exit_val(char *arg, t_env_s *env_s)
{
	char	*tmp;

	tmp = ft_itoa(env_s->exit_status);
	arg = ft_strdup(tmp);
	free(tmp);
	return (arg);
}

/*

static void	child_init_signal(int *len, char **temp)
{
	*len = 0;
	*temp = NULL;
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

static void	child_set_tmp(char **old_temp, char **temp, char *line)
{
	*old_temp = *temp;
	*temp = ft_strjoin(*temp, line);
	free(*old_temp);
}

static void	child_add_history(char **line)
{
	if (**line)
		add_history(*line);
}

static void	child_write(int len, char **temp, int fd[], char **line)
{
	len = ft_strlen(*temp);
	write(fd[1], &len, sizeof(int));
	write(fd[1], *temp, len);
	free(*temp);
	free(*line);
}

void	ft_child(int fd[])
{
	char	*line;
	char	*temp;
	int		len;
	char	*old_temp;

	child_init_signal(&len, &temp);
	while (1)
	{
		line = readline("> ");
		if (line && is_only_whitespace(line))
		{
			free(line);
			continue ;
		}
		if (!line)
			exit(0);
		child_add_history(&line);
		child_set_tmp(&old_temp, &temp, line);
		if (line && is_tail_char(line[ft_strlen(line) - 1]))
		{
			child_write(len, &temp, fd, &line);
			exit(0);
		}
		free(line);
	}
}

int	ft_parent(char **input, int fd[])
{
	int		len;
	char	*temp;
	char	*old_input;

	len = 0;
	temp = NULL;
	if (read(fd[0], &len, sizeof(int)) < 0)
		temp = malloc(len + 1);
	if (!(temp))
		return (1);
	if (read(fd[0], temp, len) < 0)
	{
		free(temp);
		close(fd[0]);
		return (6);
	}
	temp[len] = '\0';
	{
		old_input = *input;
		*input = ft_strjoin(*input, temp);
		free(old_input);
	}
	free(temp);
	return (0);
}

int	get_in_child(char **input, t_env_s *env_s)
{
	int	pid_t;
	int	status;
	int	fd[2];

	if (pipe(fd) < 0)
		return (1);
	pid_t = fork();
	if (pid_t < 0)
		return (2);
	if (pid_t == 0)
	{
		close(fd[0]);
		ft_child(fd);
	}
	waitpid(pid_t, &status, 0);
	close(fd[1]);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		env_s->last_arg = "2";
		env_s->exit_status = 130;
		close(fd[0]);
		return (130);
	}
	return (ft_parent(input, fd));
} */

/*
	//if ((*input)[(*i)] == '\0' || (*input)[(*i)] == '\n' || !(*input)[(*i)]
	//	|| is_only_whitespace(&(*input)[(*i)]))
	//{
	//	state = get_in_child(input, env_s);
	//	if (state != 130)
	//	{
	//		(*count) = 0;
	//		(*i) = 0;
	//		free(tokens);
	//		tokens = malloc(sizeof(char *) * (count_tokens((*input)) + 1));
	//		if (!tokens)
	//			return (-1);
	//	}
	//	else
	//		return (130);
	//}
*/