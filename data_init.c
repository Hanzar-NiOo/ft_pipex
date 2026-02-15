/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnioo <hnioo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 11:51:44 by hnioo             #+#    #+#             */
/*   Updated: 2026/02/03 11:51:46 by hnioo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	**get_path(char **envp)
{
	char	**path;

	path = NULL;
	if (!envp || !*envp)
		return (NULL);
	while (*envp != NULL && ft_strncmp(*envp, "PATH=", 5))
		envp++;
	if (*envp == NULL)
		return (NULL);
	else
		path = ft_split((*envp) + 5, ':');
	if (!path)
	{
		log_error("ft_split() from get_path()", MALLOC);
		return (NULL);
	}
	return (path);
}

static int	*get_pipe_fd(t_data *data)
{
	int	*pipefd;

	pipefd = NULL;
	pipefd = malloc(sizeof(int) * 2);
	if (!pipefd)
		exit_failure(data, "malloc() from get_pipe_fd()", MALLOC, EXIT_FAILURE);
	if (pipe(pipefd) == -1)
	{
		free(pipefd);
		exit_failure(data, NULL, PIPE, EXIT_FAILURE);
	}
	return (pipefd);
}

void	data_init(int argc, char **argv, char **envp, t_data *data)
{
	data->argc = argc;
	data->argv = argv;
	data->envp = envp;
	data->path = get_path(envp);
	data->fd = get_pipe_fd(data);
}
