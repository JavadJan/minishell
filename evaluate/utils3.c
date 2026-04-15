/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:33:51 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:35 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	init_values(char ***key_val, int *i)
{
	*key_val = malloc(sizeof(char *) * 3);
	if (!*key_val)
		return (1);
	(*key_val)[0] = malloc(*i + 1);
	if (!(*key_val)[0])
	{
		free(*key_val);
		return (1);
	}
	return (0);
}

static int	malloc_and_check(char ***key_val, int *i, int *j)
{
	(*key_val)[1] = malloc((*i - *j) + 1);
	if (!(*key_val)[1])
	{
		free((*key_val)[0]);
		free(*key_val);
		return (1);
	}
	return (0);
}

char	**ft_split_export(char *str, char c)
{
	int		i;
	char	**key_val;
	int		j;
	char	*args;

	args = str;
	i = 0;
	while (args[i] == ' ')
		i++;
	while (args[i] != c && args[i] != '\0')
		i++;
	if (init_values(&key_val, &i))
		return (NULL);
	ft_strlcpy(key_val[0], args, i + 1);
	if (args[i] == c)
		i++;
	j = i;
	while (args[i])
		i++;
	if (malloc_and_check(&key_val, &i, &j))
		return (NULL);
	ft_strlcpy(key_val[1], &args[j], (i - j) + 1);
	key_val[2] = NULL;
	return (key_val);
}
