/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   her_doc_token.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 20:43:05 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:26 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*get_content(char ***token, int *count, int *j, char *input)
{
	char	*first_line;
	char	**delims;
	char	*temp;

	first_line = NULL;
	first_line = get_first_delim(token, &input[(*j)], count);
	temp = first_line;
	delims = ft_split_export(temp, ' ');
	(*j) += ft_strlen(first_line);
	while (input[(*j)] == ' ' || input[(*j)] == '\t')
		(*j)++;
	if (!input[(*j)])
	{
		free_array(delims);
		free(first_line);
		first_line = NULL;
		return (ft_strdup(input));
	}
	(*token)[*count] = contetn((*j), input, delims[0]);
	(*count)++;
	free_array(delims);
	return (first_line);
}

void	get_cmd_portion(char *delims, t_env_s *env_s)
{
	char	*front;
	char	*copy_front;

	front = NULL;
	copy_front = NULL;
	front = ft_strdup(delims);
	copy_front = front;
	while (*front && (*front == ' ' || *front == '\n'))
		front++;
	if (*front == '\n')
		front++;
	if (ft_strlen(front) >= 1)
		env_s->append_doc = tokenize(front, env_s);
	if (copy_front)
		free(copy_front);
	copy_front = NULL;
}

int	close_doc(char **split_line, char *delims)
{
	int	i;

	i = 0;
	while (split_line[i] && ft_strncmp(delims, split_line[i],
			ft_strlen(delims)) != 0)
		i++;
	return (i);
}

char	**ft_trim(char *first_line)
{
	char	*trim;

	trim = first_line;
	while (*trim == ' ' || *trim == '\n')
		trim++;
	return (ft_split_export(trim, ' '));
}

int	delim_token(char ***token, char *input, int *count, t_env_s *env_s)
{
	int		j;
	char	*first_line;
	char	**split_line;
	char	*str;
	char	**delims;

	j = syntax_err(input, env_s);
	if (j == -1)
		return (-1);
	first_line = get_content(token, count, &j, input);
	delims = ft_trim(first_line);
	split_line = ft_split(&input[j], '\n');
	str = ft_strnstr(&input[j], delims[0], ft_strlen(&input[j]));
	get_cmd_portion(delims[1], env_s);
	if (split_line[close_doc(split_line, delims[0])])
	{
		(*token)[*count] = ft_strdup(delims[0]);
		(*count)++;
		free_func(&delims, &split_line, &first_line);
		return ((ft_strlen(input) - ft_strlen(str)) + ft_strlen(delims[0]));
	}
	free_func(&delims, &split_line, &first_line);
	return (ft_strlen(input));
}

/*
	//front = ft_strdup(delims[1]);
	//copy_front = front;
	//while (*front && (*front == ' ' || *front == '\n'))
	//	front++;
	//if (*front == '\n')
	//	front++;
	//if (ft_strlen(front) >= 1)
	//	env_s->append_doc = tokenize(front, env_s);


*/