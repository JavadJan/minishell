/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_env.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asemykin <asemykin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:21:10 by asemykin          #+#    #+#             */
/*   Updated: 2025/07/03 16:41:48 by asemykin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// void	run_child_process(char **args)
//{

//}

// static char	**check_qoutes(t_env_s *env_s, char ***args)
//{
//	char	*combined;
//	char	*line;
//	int		i;
//	int		pid_x;

//	i = 0;
//	combined = NULL;
//	while ((*args)[i])
//	{
//		if (ft_strchr((*args)[i], '"'))
//		{
//			pid_x = fork();
//			if (pid_x < 0)
//				return (NULL);
//			if (pid_x == 0)
//			{
//				combined = (*args)[i];
//				signal(SIGINT, SIG_DFL);
//				signal(SIGQUIT, SIG_DFL);
//				while (ft_strchr(line, '"'))
//				{
//					line = readline(">");
//					if (*line)
//						add_history(line);

//				}
//			}

//		}

//	}
//	if ()

//	combined = strdup(arg);
//	if (!combined)
//		return ;
//	while (ft_strchr(combined, '"') != 0)
//	{
//		line = readline("dquote>"); // take from prompt
//		if (!line)
//		{
//			free(combined);
//			return ;
//		}
//		if (*line)
//			add_history(line);
//		combined = ft_strjoin(combined, "\n");
//		combined = ft_strjoin(combined, line);
//		if (!combined)
//			return ;
//		if (ft_strchr(line, '"') != 0)
//		{
//			free(line);
//			break ;
//		}
//		free(line);
//	}
//	free(combined);
//}

int	update_env(t_env_s *env_s, char **args)
{
	char	**key_value;
	int		i;

	key_value = NULL;
	i = 1;
	while (args[i])
	{
		if ((ft_strncmp(args[i], "=", ft_strlen(args[i])) == 0)
			|| args[i][0] == '=')
			return (error_export(args[i], env_s, args));
		key_value = ft_split_export(args[i], '=');
		if (key_value[0] && args[i][0] != '=' && ft_strchr(args[i], '='))
		{
			if (exist_in_env(env_s->env, key_value) == 0)
				modify_env(&(env_s->env), key_value);
			else
				add_env(&(env_s->env), key_value);
		}
		i++;
		free_array(key_value);
	}
	add_last_arg(args, env_s);
	return (0);
}

void	update_shlvl(t_env_s *env_s)
{
	t_env_list	*temp;
	int			old;
	char		*new_val;

	temp = env_s->env;
	while (temp)
	{
		if (ft_strncmp(temp->name, "SHLVL", ft_strlen(temp->name)) == 0)
		{
			old = ft_atoi(temp->val);
			if (!old)
				return ;
			old += 1;
			new_val = ft_itoa(old);
			if (!new_val)
				return ;
			free(temp->val);
			temp->val = ft_strdup(new_val);
			free(new_val);
			break ;
		}
		temp = temp->next;
	}
}
