/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_here_doc_token.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:57:10 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:24 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_first_delim(char ***token, char *input, int *count)
{
	int		j;
	int		start;
	char	*first_line;
	char	**delims;

	j = 0;
	first_line = NULL;
	while (input[j] == ' ')
		j++;
	start = j;
	while (input[j] && input[j] != '\n')
		j++;
	first_line = malloc((j - start) + 1);
	if (!first_line)
		return (NULL);
	ft_strlcpy(first_line, input, j + 1);
	delims = ft_split_export(first_line, ' ');
	(*token)[*count] = ft_strdup(delims[0]);
	(*count)++;
	free_array(delims);
	return (first_line);
}

char	*contetn(int j, char *input, char *delims)
{
	int		i;
	int		len_contetn;
	char	*token;
	char	**split_oef;

	split_oef = ft_split(&input[j], '\n');
	i = 0;
	len_contetn = 0;
	while (split_oef[i] && ft_strncmp(delims, split_oef[i],
			ft_strlen(delims)) != 0)
		len_contetn += ft_strlen(split_oef[i++]);
	token = malloc(len_contetn + i + 1);
	if (!token)
	{
		free_array(split_oef);
		return (NULL);
	}
	ft_strlcpy(token, &input[j], len_contetn + i + 1);
	free_array(split_oef);
	return (token);
}

int	syntax_err(char *input, t_env_s *env_s)
{
	int	j;

	j = 0;
	while (input[j] == ' ' || input[j] == '\t')
		j++;
	if (input[j] == '\0' || input[j] == '\n')
	{
		printf("bash: syntax error near unexpected token `newline'\n");
		env_s->exit_status = 2;
		free_func(NULL, NULL, &env_s->last_arg);
		env_s->last_arg = ft_strdup("2");
		return (-1);
	}
	if (is_tail_char(input[j]) == 0)
	{
		printf("bash: syntax error near unexpected token `%c'\n", input[j]);
		env_s->exit_status = 2;
		return (-1);
	}
	return (j);
}
