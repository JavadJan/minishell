/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_envp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:21:00 by asemykin          #+#    #+#             */
/*   Updated: 2025/07/03 21:47:54 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	len_env(t_env_list *env_table)
{
	int	len;

	len = 0;
	while (env_table)
	{
		env_table = env_table->next;
		len++;
	}
	return (len);
}

static int	init_values(char ***envp, int *i, t_env_list **temp,
		t_env_list *env_table)
{
	*envp = malloc(sizeof(char *) * (len_env(env_table) + 1));
	if (!*envp)
		return (1);
	*i = 0;
	*temp = env_table;
	return (0);
}

static void	set_val(t_env_list *temp, int *i, char ***envp)
{
	char	*str;

	str = ft_strjoin(temp->name, "=");
	if (!str)
	{
		while (*i > 0)
			free((*envp)[--(*i)]);
		free(*envp);
		return ;
	}
	(*envp)[*i] = ft_strjoin(str, temp->val);
	free(str);
}

char	**build_envp(t_env_list *env_table)
{
	int			i;
	char		**envp;
	t_env_list	*temp;

	if (init_values(&envp, &i, &temp, env_table))
		return (NULL);
	while (temp)
	{
		if (temp->val)
			set_val(temp, &i, &envp);
		else
			envp[i] = ft_strdup(temp->name);
		if (!envp[i])
		{
			while (i > 0)
				free(envp[--i]);
			free(envp);
			return (NULL);
		}
		temp = temp->next;
		i++;
	}
	envp[i] = NULL;
	return (envp);
}
