/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_tokens.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:07:07 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:25 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	toke_or_and(char **input, int *count, char **tokens, int *i)
{
	if ((*input)[*i] == '&' && (*input)[*i + 1] == '&')
		tokens[(*count)] = ft_strdup("&&");
	else
		tokens[(*count)] = ft_strdup("||");
	(*count)++;
	(*i) += 2;
	return (0);
}

static int	d_s_qoutes(char *input, int *i, char ***tokens, int *count)
{
	char	*temp;
	int		start;

	temp = NULL;
	start = (*i);
	if (input[(*i)] == '"')
		(*i) += dd_qoutes((char *)&input[*i], &(*tokens)[*count]);
	else
		(*i) += ss_qoutes((char *)&input[*i], &(*tokens)[*count]);
	if (start > 0 && is_not_sym_char(input[start - 1]))
	{
		if (*count > 0)
		{
			temp = ft_strjoin((*tokens)[(*count) - 1], (*tokens)[(*count)]);
			free((*tokens)[(*count) - 1]);
			free((*tokens)[(*count)]);
			(*tokens)[(*count) - 1] = ft_strdup(temp);
			free(temp);
			(*count)--;
		}
	}
	(*count)++;
	return (0);
}

static void	handle_redirections_and_symbols(char *input, t_fth *fths,
		char **tokens, t_env_s *env_s)
{
	(void)env_s;
	if (input[fths->i] == '<' && input[fths->i + 1] == '<')
	{
		tokens[fths->count] = ft_strdup("<<");
		(fths->count)++;
		fths->i += 2;
	}
	else if (input[fths->i] == '>' && input[fths->i + 1] == '>')
	{
		tokens[fths->count] = ft_strdup(">>");
		(fths->count)++;
		fths->i += 2;
	}
	else if (is_simple_symbol(input[fths->i]))
		handle_simple_symbol(input, &fths->i, &fths->count, tokens);
	else
		handle_general_token(input, &fths->i, &fths->count, tokens);
}

static int	init_values(char *input, t_fth *fths, char **input_tmp,
		char ***tokens)
{
	fths->i = 0;
	fths->count = 0;
	(void)fths;
	*input_tmp = input;
	*tokens = malloc(sizeof(char *) * (count_tokens(input) + 1));
	if (!*tokens)
		return (1);
	return (0);
}

char	**fill_tokens(char *input, t_env_s *env_s)
{
	char	*input_tmp;
	char	**tokens;
	t_fth	*fths;

	fths = malloc(sizeof(t_fth));
	if (!fths)
		return (NULL);
	if (init_values(input, fths, &input_tmp, &tokens))
		return (NULL);
	while (input_tmp[fths->i])
	{
		if (input_tmp[fths->i] == '"' || input_tmp[fths->i] == '\'')
			d_s_qoutes(input_tmp, &fths->i, &tokens, &fths->count);
		else if ((input_tmp[fths->i] == '&' && input_tmp[fths->i + 1] == '&')
			|| (input_tmp[fths->i] == '|' && input_tmp[fths->i + 1] == '|'))
		{
			if (toke_or_and(&input_tmp, &fths->count, tokens, &fths->i) != 0)
				return (NULL);
		}
		else
			handle_redirections_and_symbols(input_tmp, fths, tokens, env_s);
	}
	tokens[fths->count] = NULL;
	free(fths);
	return (tokens);
}
