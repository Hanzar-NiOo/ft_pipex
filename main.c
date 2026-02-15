/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnioo <hnioo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 11:52:10 by hnioo             #+#    #+#             */
/*   Updated: 2026/02/03 11:52:13 by hnioo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	t_data	data;
	int		status;

	if (argc != 5)
	{
		log_error("Error", ARGUMENTS);
		log_guide_instructions();
		return (EXIT_FAILURE);
	}
	data_init(argc, argv, envp, &data);
	status = pipex_process(&data);
	close_and_free(&data);
	return (status);
}
