/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:32:26 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:34 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	control(char *token)
{
	if (token && (ft_strncmp(token, "|", ft_strlen(token)) == 0
			|| ft_strncmp(token, "||", ft_strlen(token)) == 0
			|| ft_strncmp(token, "&&", ft_strlen(token)) == 0))
		return (1);
	return (0);
}

int	control2(char *token)
{
	if (token && (ft_strncmp(token, "|", ft_strlen(token)) == 0
			|| ft_strncmp(token, "||", ft_strlen(token)) == 0
			|| ft_strncmp(token, "&&", ft_strlen(token)) == 0
			|| ft_strncmp(token, ";", ft_strlen(token)) == 0))
		return (1);
	return (0);
}

int	all_s(char *token)
{
	if (token && (ft_strncmp(token, "|", ft_strlen(token)) == 0
			|| ft_strncmp(token, "||", ft_strlen(token)) == 0
			|| ft_strncmp(token, "&&", ft_strlen(token)) == 0
			|| ft_strncmp(token, ";", ft_strlen(token)) == 0
			|| ft_strncmp(token, "<<", ft_strlen(token)) == 0
			|| ft_strncmp(token, "<", ft_strlen(token)) == 0
			|| ft_strncmp(token, ">>", ft_strlen(token)) == 0
			|| ft_strncmp(token, ">", ft_strlen(token)) == 0
			|| ft_strncmp(token, "(", ft_strlen(token)) == 0
			|| ft_strncmp(token, "()", ft_strlen(token)) == 0))
		return (1);
	return (0);
}

int	redir(char *token)
{
	if (token && (ft_strncmp(token, "<<", ft_strlen(token)) == 0
			|| ft_strncmp(token, "<", ft_strlen(token)) == 0
			|| ft_strncmp(token, ">>", ft_strlen(token)) == 0
			|| ft_strncmp(token, ">", ft_strlen(token)) == 0))
		return (1);
	return (0);
}

void	free_func(char ***str1, char ***str2, char **str3)
{
	if (str1 && *str1)
	{
		free_array(*str1);
		*str1 = NULL;
	}
	if (str2 && *str2)
	{
		free_array(*str2);
		*str2 = NULL;
	}
	if (str3 && *str3)
	{
		free(*str3);
		*str3 = NULL;
	}
}
