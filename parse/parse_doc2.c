/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_doc2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:49 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:10 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	start_content(char ***tokens)
{
	int	i;

	i = 0;
	while ((*tokens)[i])
	{
		if (ft_strcmp((*tokens)[i], "\n") == 0)
			return (i);
		i++;
	}
	return (-1);
}

int	detect_closer(char ***tokens, char *f_d)
{
	int	i;
	int	is_start;
	int	is_end;

	i = 0;
	while ((*tokens)[i])
	{
		if (ft_strcmp((*tokens)[i], f_d) == 0)
		{
			is_start = 0;
			is_end = 0;
			if (i == 0)
				is_start = 1;
			else if (ft_strcmp((*tokens)[i - 1], "\n") == 0)
				is_start = 1;
			if ((*tokens)[i + 1] == NULL)
				is_end = 1;
			else if (ft_strcmp((*tokens)[i + 1], "\n") == 0)
				is_end = 1;
			if (is_start && is_end)
				return (i);
		}
		i++;
	}
	return (-1);
}

// void	ft_chl(int fd[], char **filename, t_env_s *env_s)
//{
//	char	*input;
//	char	*content;
//	char	*temp;
//	char	*new_content;

//	content = ft_strdup("");
//	temp = NULL;
//	while (1)
//	{
//		input = readline(">");
//		if (!input)
//			exit(error_input(content, fd));
//		if (ft_strncmp(input, filename[0], ft_strlen(input)) == 0
//			&& ft_strlen(input) == ft_strlen(filename[0]))
//			exit(write_in_pipe(env_s, content, fd, input));
//		temp = ft_strjoin(input, "\n");
//		if (temp)
//		{
//			new_content = ft_strjoin(content, temp);
//			free(content);
//			free(temp);
//			content = new_content;
//		}
//		free(input);
//	}
//}
