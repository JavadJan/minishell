/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:40 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:16 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//char	**ret_filename(char *str, char **filename, int fd[])
//{
//	int		i;
//	char	**files;

//	i = 0;
//	files = NULL;
//	files = malloc(sizeof(char *) * 4);
//	if (!files)
//		return (NULL);
//	i = 0;
//	while (i < 3)
//	{
//		if (i == 0 || i == 2)
//			files[i] = ft_strdup(filename[0]);
//		if (i == 1)
//			files[i] = str;
//		i++;
//	}
//	close(fd[0]);
//	files[i] = NULL;
//	free_array(filename);
//	filename = NULL;
//	return (files);
//}

//int	write_in_pipe(t_env_s *env_s, char *co, int fd[], char *input)
//{
//	int	len;

//	len = 0;
//	co = convert_all_env_heredoc(co, env_s);
//	len = ft_strlen(co);
//	write(fd[1], &len, sizeof(int));
//	write(fd[1], co, len);
//	free(co);
//	co = NULL;
//	free(input);
//	input = NULL;
//	close(fd[1]);
//	return (0);
//}

//int	error_input(char *co, int fd[])
//{
//	free(co);
//	co = NULL;
//	close(fd[1]);
//	return (1);
//}
