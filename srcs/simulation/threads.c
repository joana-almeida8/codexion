/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 17:16:40 by jreis-de          #+#    #+#             */
/*   Updated: 2026/12/29 19:06:31 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

// Implement the logic for the coder's routine here
// This may include acquiring dongles, compiling, debugging, etc.
void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (coder->compiles_done <= coder->compiles_required
		&& coder->state != BURNED_OUT)
	{
	}
	return (NULL);
}

// Implement the logic for monitoring the simulation here
// This may include checking coder states, logging, etc.
void	*monitor_simulation(void *arg)
{
	t_simulation	*sim;

	sim = (t_simulation *)arg;
	while (sim->coders->compiles_done < sim->args->compiles_required
		&& sim->valid_coders > 0)
	{
	}
	return (NULL);
}
