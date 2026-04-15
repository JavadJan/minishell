/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   n_pmt_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 13:36:24 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:02 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	**fill_files(char **filename, int fd[], char **str)
{
	int		i;
	char	**files;

	free(*str);
	files = NULL;
	i = 0;
	files = malloc(sizeof(char *) * 4);
	if (!files)
		return (NULL);
	while (i < 3)
	{
		if (i == 0 || i == 2)
			files[i] = ft_strdup(filename[0]);
		if (i == 1)
			files[i] = ft_strdup("");
		i++;
	}
	close(fd[0]);
	files[i] = NULL;
	free_array(filename);
	filename = NULL;
	return (files);
}

char	**return_filename(char *str, char **filename, int fd[])
{
	int		i;
	char	**files;

	i = 0;
	files = NULL;
	if (str && filename[0] && ft_strncmp(filename[0], str, ft_strlen(str))
		&& ft_strlen(str) == ft_strlen(filename[0]))
		return (fill_files(filename, fd, &str));
	files = malloc(sizeof(char *) * 4);
	if (!files)
		return (NULL);
	while (i < 3)
	{
		if (i == 0 || i == 2)
			files[i] = ft_strdup(filename[0]);
		if (i == 1)
			files[i] = str;
		i++;
	}
	close(fd[0]);
	files[i] = NULL;
	free_func(NULL, &filename, NULL);
	return (files);
}

int	error_input(char *co, int fd[], char *s)
{
	printf("warning: here-document end-of-file (wanted `%s')\n", s);
	free(co);
	co = NULL;
	close(fd[1]);
	return (1);
}
