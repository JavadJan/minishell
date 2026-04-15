/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_built_in_3.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:58:38 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:40 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	exit_numeric(char **str_trim)
{
	free(*str_trim);
	write(2, "exit: numeric argument required\n", 32);
	return (2);
}

static int	exit_arguments(char **str_trim, t_env_s *env_s)
{
	free(*str_trim);
	write(2, " too many arguments\n", 20);
	env_s->exit_status = 1;
	return (1);
}

static int	check_valid(char **args, t_env_s *env_s)
{
	if (!args[1])
	{
		env_s->exit_run = -131;
		return (1);
	}
	return (0);
}

static void	set_exit_code(char **str_trim, t_env_s *env_s)
{
	int	exit_code;

	exit_code = ft_atoi(*str_trim);
	free(*str_trim);
	env_s->exit_run = -130;
	env_s->exit_status = exit_code;
}

int	ft_exit(char **args, t_env_s *env_s)
{
	int		i;
	char	*str_trim;

	if (check_valid(args, env_s))
		return (0);
	str_trim = trim_open_quotes(args[1]);
	if (str_trim)
	{
		i = 0;
		if (str_trim[i] == '-' || str_trim[i] == '+')
			i++;
		while (str_trim[i])
		{
			if (str_trim[i] < '0' || str_trim[i] > '9')
				exit(exit_numeric(&str_trim));
			i++;
		}
		if (args[2])
			return (exit_arguments(&str_trim, env_s));
		set_exit_code(&str_trim, env_s);
		return (env_s->exit_status);
	}
	env_s->exit_run = -131;
	return (0);
}
