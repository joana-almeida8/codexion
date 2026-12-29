/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:26:41 by jreis-de          #+#    #+#             */
/*   Updated: 2026/12/29 18:44:56 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	parse_debug(t_args *input)
{
	printf("=== Parsed input ===\n");
	printf("Number of coders: %d\n", (int)input->number_of_coders);
	printf("Time to burnout: %d\n", (int)input->time_to_burnout);
	printf("Time to compile: %d\n", (int)input->time_to_compile);
	printf("Time to debug: %d\n", (int)input->time_to_debug);
	printf("Time to refactor: %d\n", (int)input->time_to_refactor);
	printf("Compiles required: %d\n", (int)input->compiles_required);
	printf("Dongle cooldown: %d\n", (int)input->dongle_cooldown);
	printf("Scheduler: %u\n", input->scheduler);
}

int	main(int ac, char **av)
{
	t_args	args;

	if (parse_input(ac, av, &args))
		return (1);
	parse_debug(&args);
	if (simulation_manager(&args))
		return (1);
	return (0);
}
