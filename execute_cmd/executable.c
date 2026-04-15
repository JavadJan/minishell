/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executable.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:38:07 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:57 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*path_dir(char *dir, char *cmd)
{
	char	*tmp;
	char	*full_path;

	tmp = NULL;
	full_path = NULL;
	tmp = ft_strjoin(dir, "/");
	full_path = ft_strjoin(tmp, cmd);
	free(tmp);
	return (full_path);
}

char	*get_env_value(t_env_list *envp, const char *key, char *cmd)
{
	size_t		key_len;
	t_env_list	*temp;

	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		else
			return (NULL);
	}
	temp = envp;
	if (!temp || !key)
		return (NULL);
	key_len = ft_strlen(key);
	while (temp)
	{
		if (temp->name && ft_strncmp(temp->name, key, key_len) == 0)
			return (temp->val);
		temp = temp->next;
	}
	return (NULL);
}

static char	*yes_dir(char *cmd)
{
	if (access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	else
		return (NULL);
}

// static char **set_dir(char *cmd, t_env_s *env_s)
// {
// 	char	*path;
// 	char	**dir;

// 	path = get_env_value(env_s->env, "PATH", cmd);
// 	if (!path || *path == '\0')
// 		return (NULL);
// 	dir = ft_split(path, ':');
// 	free(path);
// 	return (dir);
// }

static char	**set_dir(char *cmd, t_env_s *env_s)
{
	char	*path;
	char	**dir;

	path = get_env_value(env_s->env, "PATH", cmd);
	if (!path || *path == '\0')
		return (NULL);
	dir = ft_split(path, ':');
	if (!dir)
		return (NULL);
	return (dir);
}

char	*executable(char *cmd, t_env_s *env_s)
{
	char	*path_cmd;
	char	**dir;
	int		i;

	path_cmd = NULL;
	if (ft_strchr(cmd, '/'))
		return (yes_dir(cmd));
	dir = set_dir(cmd, env_s);
	if (!dir)
		return (NULL);
	i = 0;
	while (dir[i])
	{
		path_cmd = path_dir(dir[i++], cmd);
		if (access(path_cmd, X_OK) == 0)
		{
			free_array(dir);
			return (path_cmd);
		}
		free(path_cmd);
	}
	free_array(dir);
	return (NULL);
}

/*
static char	*path_dir(char *dir, char *cmd)
{
	int		len;
	char	**path;
	char	*p;
	char	*p_tmp;
	char	**command;

	len = 0;
	path = ft_split(dir, '/');
	while (path[len])
		len++;
	p_tmp = ft_strjoin(path[len - 1], "/");
	len = 0;
	command = ft_split(cmd, '/');
	while (command[len])
		len++;
	cmd = ft_strdup(command[len - 1]);
	p = ft_strjoin(p_tmp, cmd);
	free(cmd);
	free(p_tmp);
	free_array(path);
	free_array(command);
	return (p);
}*/
/*
char	*executable(char *cmd, t_env_s *env_s)
{
	char	*path_cmd;
	char	*path_cmd_tmp;
	char	**dir;
	int		i;

	i = 0;
	if (ft_strchr(cmd, '/'))
		return (yes_dir(cmd));
	dir = set_dir(cmd, env_s);
	if (!dir)
		return (NULL);
	while (dir[i])
	{
		path_cmd_tmp = path_dir(dir[i++], cmd);
		path_cmd = ft_strjoin("/", path_cmd_tmp);
		free(path_cmd_tmp);
		if (access(path_cmd, X_OK) == 0)
		{
			free_array(dir);
			return (path_cmd);
		}
		free(path_cmd);
	}
	free_array(dir);
	return (0);
}*/