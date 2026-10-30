/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:26:41 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/30 20:34:09 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	main(int ac, char	**av)
{
	t_input	*input;

	input = parse_input(ac, av);
	if (!input)
		return (free(input), 1);

	// Print parsed input for debugging
	printf("=== Parsed input ===\n");
	printf("Number of coders: %d\n", (int)input->number_of_coders);
	printf("Time to burnout: %d\n", (int)input->time_to_burnout);
	printf("Time to compile: %d\n", (int)input->time_to_compile);
	printf("Time to debug: %d\n", (int)input->time_to_debug);
	printf("Time to refactor: %d\n", (int)input->time_to_refactor);
	printf("Compiles required: %d\n", (int)input->compiles_required);
	printf("Dongle cooldown: %d\n", (int)input->dongle_cooldown);
	printf("Scheduler: %s\n", (char *)input->scheduler);
	return (0);
}
