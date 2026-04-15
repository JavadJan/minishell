/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_tokens_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 14:32:36 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:23 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_symbol_filltoken(const char t_char)
{
	return (t_char && !is_space(t_char) && t_char != '|' && t_char != ';'
		&& t_char != '&' && t_char != '<' && t_char != '>' && t_char != '('
		&& t_char != ')' && t_char != '"' && t_char != '\'' && t_char != '\n');
}

void	handle_general_token(char *input, int *i, int *count, char **tokens)
{
	int		j;
	char	*temp;

	if (!is_space(input[*i]))
	{
		j = *i;
		while (is_symbol_filltoken(input[*i]))
			(*i)++;
		tokens[*count] = malloc(*i - j + 1);
		ft_strlcpy(tokens[*count], &input[j], *i - j + 1);
		if (j > 0 && *count > 0 && is_not_sym_char(input[j - 1]) != 0)
		{
			temp = ft_strjoin(tokens[*count - 1], tokens[*count]);
			free(tokens[*count - 1]);
			free(tokens[*count]);
			tokens[*count - 1] = ft_strdup(temp);
			free(temp);
			(*count)--;
		}
		(*count)++;
	}
	else
		(*i)++;
}

int	is_simple_symbol(char c)
{
	return (c == '|' || c == ';' || c == '<' || c == '>' || c == ',' || c == '('
		|| c == ')' || c == '\n');
}

void	handle_simple_symbol(char *input, int *i, int *count, char **tokens)
{
	tokens[*count] = malloc(2);
	if (tokens[*count])
		ft_strlcpy(tokens[*count], &input[*i], 2);
	(*count)++;
	(*i)++;
}
