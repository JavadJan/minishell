/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_env_tokens.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:35:01 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:29 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	write_to_result(t_qh *qvar)
{
	char	*tmp;

	tmp = qvar->value;
	if (qvar->value)
	{
		while (*tmp)
		{
			qvar->result[qvar->j++] = *tmp++;
		}
		free(qvar->value);
		qvar->value = NULL;
	}
	else
	{
		qvar->x = 0;
		qvar->result[qvar->j] = '$';
		qvar->j++;
		while (qvar->x < qvar->k)
		{
			qvar->result[qvar->j] = qvar->var_name[qvar->x];
			qvar->j++;
			qvar->x++;
		}
	}
}

int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

int	count_token(char **tokens)
{
	int	i;

	if (!tokens)
		return (0);
	i = 0;
	while (tokens[i])
		i++;
	return (i);
}

int	init_value(char ***tmp_token, char ***tokens, int *i, int *j)
{
	if (!*tokens)
		return (1);
	*tmp_token = malloc(sizeof(char *) * (count_token(*tokens) + 1));
	if (!*tmp_token)
		return (1);
	*i = 0;
	*j = 0;
	return (0);
}
