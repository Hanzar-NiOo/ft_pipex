/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_management.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnioo <hnioo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 11:52:03 by hnioo             #+#    #+#             */
/*   Updated: 2026/02/15 17:12:31 by hnioo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	access_file(t_data *data, char *filename, int process)
{
	if (process == 0)
	{
		if (access(filename, F_OK) == -1)
			exit_failure(data, filename, EXISTENCE, EXIT_FAILURE);
		else if (access(filename, R_OK) == -1)
			exit_failure(data, filename, PERMISSION, EXIT_FAILURE);
	}
	else
	{
		if (access(filename, F_OK) == 0 && access(filename, W_OK) == -1)
			exit_failure(data, filename, PERMISSION, EXIT_FAILURE);
	}
}

void	open_file(t_data *data, int process)
{
	if (process == 0)
	{
		access_file(data, data->argv[1], process);
		data->infile = open(data->argv[1], O_RDONLY);
		if (data->infile == -1)
			exit_failure(data, data->argv[1], EXISTENCE, EXIT_FAILURE);
	}
	else
	{
		access_file(data, data->argv[4], process);
		data->outfile = open(data->argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (data->outfile == -1)
			exit_failure(data, data->argv[4], EXISTENCE, EXIT_FAILURE);
	}
}

void	close_fd(t_data *data)
{
	if (!data->fd)
		return ;
	if (data->fd[0] > 0)
		close(data->fd[0]);
	if (data->fd[1] > 0)
		close(data->fd[1]);
	free(data->fd);
	data->fd = NULL;
}

void	close_and_free(t_data *data)
{
	close_fd(data);
	// free_char_double_pointer(data->path);
}
