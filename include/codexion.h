/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:27:17 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/30 18:56:18 by jreis-de         ###   ########.fr       */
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

// PARSE
t_input	*parse_input(int ac, char **av);
t_input	*init_input_stack(void);
int		process_arg(int arg_nbr, char *arg, t_input *input);
int		validate_arg(int arg_nbr, char *av_arg, t_input *input);
int		add_to_struct(int arg_nbr, char *av_arg, t_input *input);
void	free_input(t_input *input);
void	ft_error(char *message);
int		ft_isdigit(int c);
int		validate_digits(char *str);
char	*ft_strdup(char *src);
long	ft_atol(char *str);

#endif
