/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:41:51 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:27 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	s_qoutes(char *input, int *count)
{
	int	i;

	i = 1;
	(*count)++;
	while (input[i] && input[i] != '\'')
		i++;
	if (input[i] == '\'')
		i++;
	return (i);
}

static int	d_qoutes(char *input, int *count)
{
	int	i;

	i = 1;
	(*count)++;
	while (input[i] && input[i] != '"')
		i++;
	if (input[i] == '"')
		i++;
	return (i);
}

static void	counter(int *count, int *i)
{
	(*count)++;
	(*i) += 2;
}

static void	helper(char *input, int *count, int *i)
{
	if (input[*i] == '|' || input[*i] == ';' || input[*i] == '<'
		|| input[*i] == '>' || input[*i] == ',' || input[*i] == '('
		|| input[*i] == ')' || input[*i] == '\n')
	{
		(*count)++;
		(*i)++;
	}
	else if (!is_space(input[*i]))
	{
		(*count)++;
		while (input[*i] && !is_space(input[*i]) && input[*i] != '|'
			&& input[*i] != ';' && input[*i] != '&' && input[*i] != '<'
			&& input[*i] != '>' && input[*i] != '(' && input[*i] != ')'
			&& input[*i] != '"' && input[*i] != '\'' && input[*i] != '\n')
		{
			(*i)++;
		}
	}
	else
	{
		(*i)++;
	}
}

int	count_tokens(char *input)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (input[i])
	{
		if (input[i] == '"')
			i += d_qoutes(&input[i], &count);
		else if (input[i] == '\'')
			i += s_qoutes(&input[i], &count);
		else if (input[i] == '&' && input[i + 1] == '&')
			counter(&count, &i);
		else if (input[i] == '|' && input[i + 1] == '|')
			counter(&count, &i);
		else if (input[i] == '<' && input[i + 1] == '<')
			counter(&count, &i);
		else if (input[i] == '>' && input[i + 1] == '>')
			counter(&count, &i);
		else
			helper(input, &count, &i);
	}
	return (count);
}
