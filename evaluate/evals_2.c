/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   evals_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:29:05 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:30 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_word(char *token)
{
	int	i;

	i = 0;
	while (token[i])
	{
		if (!(token[i] >= 'a' && token[i] <= 'z'))
			return (1);
		i++;
	}
	return (0);
}

int	is_only_whitespace(const char *str)
{
	while (*str)
	{
		if (!is_space((unsigned char)*str))
			return (0);
		str++;
	}
	return (1);
}

static int	str_alnum(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (!ft_isalnum(str[i]))
		{
			if (str[i] == '=')
				return (0);
			else
				return (1);
		}
		i++;
	}
	printf("\n");
	return (0);
}

static int	check_with_quotes(char *str)
{
	int	i;

	i = 0;
	while (ft_isalnum(str[i]))
		i++;
	if (str[i] == '=')
		i++;
	else
		return (1);
	if (str[i] == '"' || str[i] == '\'')
		i++;
	else
		return (1);
	return (0);
}

int	validate_export(char **arg)
{
	if (arg[1] && arg[2])
		return (0);
	else if (check_with_quotes(arg[1]) == 0)
		return (0);
	else if (arg[1][0] == '=' && !arg[1][1])
	{
		write(2, " not a valid identifier\n", 24);
		return (1);
	}
	else if (str_alnum(arg[1]))
	{
		write(2, " not a valid identifier\n", 24);
		return (1);
	}
	else if (ft_isdigit(arg[1][0]))
	{
		write(2, " not a valid identifier\n", 24);
		return (1);
	}
	else if ((ft_strchr(arg[1], '=') == 0))
		return (0);
	return (0);
}
