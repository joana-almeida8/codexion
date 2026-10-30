/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:26:30 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/30 20:38:18 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

int	add_to_struct(int arg_nbr, char *av_arg, t_input *input)
{
	if (arg_nbr == 1)
		input->number_of_coders = ft_atol(av_arg);
	else if (arg_nbr == 2)
		input->time_to_burnout = ft_atol(av_arg);
	else if (arg_nbr == 3)
		input->time_to_compile = ft_atol(av_arg);
	else if (arg_nbr == 4)
		input->time_to_debug = ft_atol(av_arg);
	else if (arg_nbr == 5)
		input->time_to_refactor = ft_atol(av_arg);
	else if (arg_nbr == 6)
		input->compiles_required = ft_atol(av_arg);
	else if (arg_nbr == 7)
		input->dongle_cooldown = ft_atol(av_arg);
	else if (arg_nbr == 8)
	{
		input->scheduler = ft_strdup(av_arg);
		if (!input->scheduler)
			return (ft_error(1, "Error: memory allocation for scheduler"), 1);
	}
	return (0);
}

int	validate_arg(int arg_nbr, char *av_arg, t_input *input)
{
	if (arg_nbr == 1 || arg_nbr == 6)
	{
		if (!ft_atol(av_arg) || ft_atol(av_arg) <= 1)
			return (ft_error(1, "Error: invalid number_of_coders value\n"
					"Expected: 1 < value < INT_MAX"), 1);
		if (arg_nbr == 6)
		{
			if (!ft_atol(av_arg) || ft_atol(av_arg) < input->number_of_coders)
				return (ft_error(1, "Error: invalid number_of_compiles_required"
						" value\nExpected: nbr_coders <= value < INT_MAX"), 1);
		}
	}
	else if (arg_nbr < 6 || arg_nbr == 7)
	{
		if (!ft_atol(av_arg) || ft_atol(av_arg) <= 0)
			return (ft_error(1, "Error: invalid time value\n"
					"Expected: 0 < value < INT_MAX"), 1);
	}
	else if (arg_nbr == 8)
	{
		if (strcmp(av_arg, "fifo") && strcmp(av_arg, "edf"))
			return (ft_error(1, "Error: invalid scheduler value\n"
					"Expected: value 'fifo' or 'edf'"), 1);
	}
	return (0);
}

int	process_arg(int arg_nbr, char *arg, t_input *input)
{
	if (arg_nbr < 8 && validate_digits(arg))
		return (ft_error(1, "Error: only digits are allowed in args 1-7"), 1);
	if (validate_arg(arg_nbr, arg, input))
		return (1);
	if (add_to_struct(arg_nbr, arg, input))
		return (1);
	return (0);
}

t_input	*parse_input(int ac, char **av)
{
	t_input	*input;
	int		arg_nbr;

	if (ac != 9)
		return (ft_error(1, "Error: expected 8 arguments"), NULL);
	input = malloc(sizeof(t_input));
	if (!input)
		return (ft_error(1, "Error: failed to allocate memory (t_input)"),
			free_input(input), NULL);
	arg_nbr = 1;
	while (av[arg_nbr])
	{
		if (process_arg(arg_nbr, av[arg_nbr], input))
			return (free_input(input), NULL);
		arg_nbr++;
	}
	return (input);
}
