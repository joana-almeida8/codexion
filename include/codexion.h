/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:27:17 by jreis-de          #+#    #+#             */
/*   Updated: 2026/12/29 19:05:03 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

// LIBRARIES
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <stdbool.h>
# include <sys/time.h>
# include <pthread.h>

// STRUCTS
typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef enum e_state
{
	WAITING,
	COMPILING,
	DEBUGGING,
	REFACTORING,
	BURNED_OUT
}	t_state;

typedef struct s_args
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				compiles_required;
	int				dongle_cooldown;
	t_scheduler		scheduler;
}	t_args;

typedef struct s_heap
{
	int				*arr;
	int				size;
	int				capacity;
}	t_heap;

typedef struct s_dongle
{
	int				id;
	long			available_at;
	pthread_mutex_t	mutex_dongle;
	t_heap			*waiting_coders;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	int				compiles_done;
	int				compiles_required;
	long			last_compile_time;
	pthread_t		coder_thread;
	t_state			state;
	struct s_dongle	*left_dongle;
	struct s_dongle	*right_dongle;
}	t_coder;

typedef struct s_simulation
{
	long			start_time;
	t_args			*args;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor;
	pthread_mutex_t	mutex_log;
	bool			mutex_log_initialized;
	int				valid_coders;
}	t_simulation;

// PARSE
int				parse_input(int ac, char **av, t_args *input);
int				process_arg(int arg_nbr, char *arg, t_args *input);
int				validate_arg(int arg_nbr, char *av_arg);
int				add_to_struct(int arg_nbr, char *av_arg, t_args *input);

int				ft_isdigit(int c);
int				validate_digits(char *str);
char			*ft_strdup(char *src);
long			to_nbr(char *str);

// SIMULATION
int				simulation_manager(t_args *args);
int				run_simulation(t_simulation *sim, bool valid_sim);
long			get_start_time(void);

t_simulation	*init_simulation(t_args *args, t_simulation *sim);
t_dongle		*init_dongles(t_args *args);
t_coder			*init_coders(t_args *args, t_dongle *dongles);

void			free_simulation(t_simulation *sim);
void			cleanup_dongles(t_dongle *dongles, int nbr_mutexes);
void			cleanup_coders(t_coder *coders);

// THREADS
void			*coder_routine(void *arg);
void			*monitor_simulation(void *arg);

// ERROR HANDLING
void			ft_error(int code, char *message);

// DEBUGGING
void			parse_debug(t_args *input);

#endif
