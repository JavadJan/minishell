/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:43:45 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:28 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*set_tmp(char **tmp_token, char **tokens, int i, int j)
{
	char	*tmp;

	if (j > 0 && tmp_token[j - 1] && ft_strncmp(tmp_token[j - 1], "<<",
			ft_strlen(tmp_token[j - 1])) == 0)
	{
		tmp = ft_strdup(tokens[i]);
	}
	else
	{
		tmp = NULL;
	}
	return (tmp);
}

static int	free_and_return_value(int j, char ***tmp_token)
{
	(*tmp_token)[j] = NULL;
	if ((*tmp_token)[0] == NULL)
	{
		free(*tmp_token);
		return (1);
	}
	return (0);
}

char	**remove_empty_token(char **tokens, t_env_s *env_s)
{
	int		i;
	int		j;
	char	*tmp;
	char	**tmp_token;

	tmp_token = NULL;
	if (init_value(&tmp_token, &tokens, &i, &j))
		return (NULL);
	while (tokens[i])
	{
		tmp = set_tmp(tmp_token, tokens, i, j);
		if (!tmp)
			tmp = convert_to_env_dsquotes(tokens[i], env_s);
		if (tmp && tmp[0] != '\0')
			tmp_token[j++] = tmp;
		else
			free_func(NULL, NULL, &tmp);
		free(tokens[i]);
		tokens[i++] = NULL;
	}
	free(tokens);
	if (free_and_return_value(j, &tmp_token))
		return (NULL);
	else
		return (tmp_token);
}
