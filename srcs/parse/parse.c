/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:26:30 by jreis-de          #+#    #+#             */
/*   Updated: 2026/11/11 15:52:03 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

int	add_to_struct(int arg_nbr, char *av_arg, t_args *input)
{
	if (arg_nbr == 1)
		input->number_of_coders = to_nbr(av_arg);
	else if (arg_nbr == 2)
		input->time_to_burnout = to_nbr(av_arg);
	else if (arg_nbr == 3)
		input->time_to_compile = to_nbr(av_arg);
	else if (arg_nbr == 4)
		input->time_to_debug = to_nbr(av_arg);
	else if (arg_nbr == 5)
		input->time_to_refactor = to_nbr(av_arg);
	else if (arg_nbr == 6)
		input->compiles_required = to_nbr(av_arg);
	else if (arg_nbr == 7)
		input->dongle_cooldown = to_nbr(av_arg);
	else if (arg_nbr == 8)
	{
		if (strcmp(av_arg, "fifo"))
			input->scheduler = FIFO;
		else if (strcmp(av_arg, "edf"))
			input->scheduler = EDF;
	}
	return (0);
}

int	validate_arg(int arg_nbr, char *av_arg, t_args *input)
{
	if (arg_nbr == 1 || arg_nbr == 6)
	{
		if (to_nbr(av_arg) <= 1)
			return (ft_error(1, "invalid number_of_coders value\n"
					"Expected: 1 < value < INT_MAX"), 1);
		if (arg_nbr == 6)
		{
			if (to_nbr(av_arg) < 0|| to_nbr(av_arg) < input->number_of_coders)
				return (ft_error(1, "invalid number_of_compiles_required"
						" value\nExpected: nbr_coders <= value < INT_MAX"), 1);
		}
	}
	else if (arg_nbr < 6 || arg_nbr == 7)
	{
		if (to_nbr(av_arg) <= 0)
			return (ft_error(1, "invalid time value\n"
					"Expected: 0 < value < INT_MAX"), 1);
	}
	else if (arg_nbr == 8)
	{
		if (strcmp(av_arg, "fifo") && strcmp(av_arg, "edf"))
			return (ft_error(1, "invalid scheduler value\n"
					"Expected: value 'fifo' or 'edf'"), 1);
	}
	return (0);
}

int	process_arg(int arg_nbr, char *arg, t_args *input)
{
	if (arg_nbr < 8 && validate_digits(arg))
		return (ft_error(1, "only digits are allowed in args 1-7"), 1);
	if (validate_arg(arg_nbr, arg, input))
		return (1);
	if (add_to_struct(arg_nbr, arg, input))
		return (1);
	return (0);
}

int	parse_input(int ac, char **av, t_args *input)
{
	int		arg_nbr;

	if (ac != 9)
		return (ft_error(1, "expected 8 arguments"), 1);
	arg_nbr = 1;
	while (av[arg_nbr])
	{
		if (process_arg(arg_nbr, av[arg_nbr], input))
			return (1);
		arg_nbr++;
	}
	return (0);
}
