/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:27:17 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/31 22:06:23 by jreis-de         ###   ########.fr       */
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
# include <pthread.h>

// STRUCTS
typedef struct s_input
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}	t_input;

typedef struct s_simulation
{
	
}	t_simulation;

// PARSE
t_input			*parse_input(int ac, char **av);
int				process_arg(int arg_nbr, char *arg, t_input *input);
int				validate_arg(int arg_nbr, char *av_arg, t_input *input);
int				add_to_struct(int arg_nbr, char *av_arg, t_input *input);

void			free_input(t_input *input);
int				ft_isdigit(int c);
int				validate_digits(char *str);
char			*ft_strdup(char *src);
long			ft_atol(char *str);

// SIMULATION
int				simulation_manager(t_input *args);
t_simulation	*init_simulation(t_input *args);
int				run_simulation(t_simulation *sim);
void			free_simulation(t_simulation *sim);


// ERROR HANDLING
void			ft_error(int code, char *message);

// DEBUGGING
void			parse_debug(t_input *input);

#endif
