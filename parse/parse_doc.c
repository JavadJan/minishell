/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_doc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:16 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:10 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// static int	ft_strcmp(const char *s1, const char *s2)
// {
// 	int	i;

// 	i = 0;
// 	while (s1[i] && s2[i])
// 	{
// 		if (s1[i] != s2[i])
// 			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
// 		i++;
// 	}
// 	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
// }

// static int	start_content(char ***tokens)
// {
// 	int	i;

// 	i = 0;
// 	while ((*tokens)[i])
// 	{
// 		if (ft_strcmp((*tokens)[i], "\n") == 0)
// 			return (i);
// 		i++;
// 	}
// 	return (-1);
// }

// int	detect_closer(char ***tokens, char *f_d)
// {
// 	int	i;
// 	int	is_start;
// 	int	is_end;

// 	i = 0;
// 	while ((*tokens)[i])
// 	{
// 		if (ft_strcmp((*tokens)[i], f_d) == 0)
// 		{
// 			is_start = 0;
// 			is_end = 0;
// 			if (i == 0)
// 				is_start = 1;
// 			else if (ft_strcmp((*tokens)[i - 1], "\n") == 0)
// 				is_start = 1;
// 			if ((*tokens)[i + 1] == NULL)
// 				is_end = 1;
// 			else if (ft_strcmp((*tokens)[i + 1], "\n") == 0)
// 				is_end = 1;
// 			if (is_start && is_end)
// 				return (i);
// 		}
// 		i++;
// 	}
// 	return (-1);
// }

static char	**get_filename(int i, char ***tokens, int *j)
{
	char	**filename;
	int		k;
	int		idx;

	filename = NULL;
	filename = ft_calloc(4, sizeof(char *));
	if (!filename)
		return (NULL);
	k = 0;
	idx = 0;
	while ((*j) < i && (*tokens)[(*j)])
	{
		filename[idx] = ft_strdup((*tokens)[(*j)]);
		if (!filename[idx])
		{
			while (k < idx)
				free(filename[k++]);
			free(filename);
			return (NULL);
		}
		(*j)++;
		idx++;
	}
	filename[idx] = NULL;
	return (filename);
}

static void	fill_file(char ***filename, char *temp)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		if (i == 1)
		{
			free((*filename)[i]);
			(*filename)[i] = ft_strdup(temp);
		}
		if (i == 2)
		{
			free((*filename)[i]);
			(*filename)[i] = ft_strdup((*filename)[0]);
		}
		i++;
	}
	free(temp);
	(*filename)[i] = NULL;
}

static void	update_tokens(char ***tokens, int start, int end)
{
	int	i;
	int	len;
	int	shift_count;

	i = start;
	len = 0;
	while ((*tokens)[len])
		len++;
	if (start < 0 || end >= len || start > end)
		return ;
	shift_count = end - start + 1;
	while (i < end)
	{
		free((*tokens)[i]);
		(*tokens)[i] = NULL;
		i++;
	}
	i = end + 1;
	while (i < len)
	{
		(*tokens)[i - shift_count] = (*tokens)[i];
		(*tokens)[i] = NULL;
		i++;
	}
	(*tokens)[len - shift_count] = NULL;
}

static char	*update_filename_tokens(char **filename, char ***tokens)
{
	int		start;
	int		end;
	char	*temp;
	char	*content;
	int		s;

	temp = ft_strdup("");
	content = NULL;
	start = start_content(tokens);
	end = detect_closer(tokens, filename[0]);
	if (start == -1 || end == -1)
	{
		free(temp);
		return (NULL);
	}
	s = start;
	while (start < end)
	{
		content = ft_strjoin(temp, (*tokens)[start]);
		free(temp);
		temp = content;
		start++;
	}
	update_tokens(tokens, s, end);
	return (temp);
}

t_ast	*make_node_doc(char ***tokens, t_node_type type, t_env_s *env_s)
{
	t_ast	*node;
	int		j;
	char	**filename;
	char	*temp;

	j = 0;
	filename = NULL;
	(void)env_s;
	filename = get_filename(1, tokens, &j);
	if (filename == NULL)
		return (NULL);
	*tokens += 1;
	temp = NULL;
	temp = update_filename_tokens(filename, tokens);
	if (temp)
	{
		fill_file(&filename, temp);
	}
	node = creat_ast_node(NULL, filename, type);
	return (node);
}
