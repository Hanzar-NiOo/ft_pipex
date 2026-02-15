/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnioo <hnioo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 11:52:26 by hnioo             #+#    #+#             */
/*   Updated: 2026/02/03 12:14:37 by hnioo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <errno.h>
# include <string.h>
# include "../libft/libft.h"

# define STDIN 0
# define STDOUT 1
# define STDERR 2

# define CMD_SUCCESS 1
# define CMD_FAIL 0
# define CMD_EXEC_ERROR -1

# define EXIT_CMD_NOT_EXECUTABLE 126
# define EXIT_CMD_NOT_FOUND 127

typedef struct s_data
{
	int		argc;
	char	**argv;
	char	**envp;
	char	**path;
	char	**cmd;
	int		*fd;
	int		infile;
	int		outfile;
	int		status;
}	t_data;

typedef enum s_error
{
	ARGUMENTS,
	MALLOC,
	PIPE,
	FORK,
	DUP2,
	EXISTENCE,
	PERMISSION,	
	COMMAND,
	DIRECTORY,
}	t_error;

// Main functions to handle piping between commands and execute them
int		pipex_process(t_data *data);
void	data_init(int argc, char **argv, char **envp, t_data *data);
void	go_to_process(t_data *data, char *command);

// Funtions to handle file and file descriptors associated with pipes
void	access_file(t_data *data, char *filename, int process);
void	open_file(t_data *data, int process);
void	close_fd(t_data *data);
void	close_and_free(t_data *data);

// Functions to log general and error messages and handle program exit
void	log_guide_instructions(void);
void	log_error(char *str, t_error type);
void	cmd_error_handling(t_data *data, char *cmd);
void	exit_failure(t_data *data, char *str, t_error type, int code);
void	exit_success(t_data *data, int code);

#endif
