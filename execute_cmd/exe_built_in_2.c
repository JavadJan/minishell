/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_built_in_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:57:44 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:39 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	check_access(char **args)
{
	if (access(args[1], X_OK) != 0)
	{
		if (errno == EACCES)
		{
			perror("minishell: cd: restricted/ ");
			return (126);
		}
	}
	return (0);
}

static int	cd_check_old(char **args, char **old_pwd, t_env_list *env_tbl)
{
	if (!*old_pwd)
	{
		free(*old_pwd);
		return (1);
	}
	if (args[1] == NULL)
	{
		args[1] = ft_strdup(get_env(env_tbl, "HOME"));
		args[2] = NULL;
	}
	if (args[2] != NULL)
	{
		free(*old_pwd);
		write(2, "minishell: cd: too many arguments\n", 34);
		return (1);
	}
	if (check_access(args) != 0)
		return (126);
	if (chdir(args[1]) != 0)
	{
		free(*old_pwd);
		write(2, "minishell: cd: No such file or directory\n", 41);
		return (1);
	}
	return (0);
}

static int	cd_check_new(char **old_pwd, char **new_pwd)
{
	if (!*new_pwd)
	{
		free(*old_pwd);
		free(*new_pwd);
		return (1);
	}
	return (0);
}

int	ft_exe_cd(char **args, t_env_list **env_tbl)
{
	char		*old_pwd;
	char		*new_pwd;
	t_env_list	*temp;
	char		*tmp;

	temp = *env_tbl;
	old_pwd = getcwd(NULL, 0);
	if (cd_check_old(args, &old_pwd, *env_tbl))
		return (1);
	new_pwd = getcwd(NULL, 0);
	if (cd_check_new(&old_pwd, &new_pwd))
		return (1);
	while (temp)
	{
		if (ft_strncmp(temp->val, old_pwd, ft_strlen(old_pwd)) == 0)
		{
			tmp = temp->val;
			temp->val = ft_strdup(new_pwd);
			free(tmp);
		}
		temp = temp->next;
	}
	free(new_pwd);
	free(old_pwd);
	return (0);
}
