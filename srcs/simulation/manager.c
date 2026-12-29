/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manager.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 20:41:59 by jreis-de          #+#    #+#             */
/*   Updated: 2026/12/29 19:03:47 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

long	get_start_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

int	run_simulation(t_simulation *sim, bool valid_sim)
{
	sim->start_time = get_start_time();
	sim->valid_coders = 0;
	while (valid_sim && sim->coders[sim->valid_coders].id
		< sim->args->number_of_coders)
	{
		if (pthread_create(&sim->coders[sim->valid_coders].coder_thread,
				NULL, coder_routine, sim->coders))
		{
			ft_error(2, "could not create coder thread");
			valid_sim = false;
			break ;
		}
		sim->coders[sim->valid_coders].last_compile_time = sim->start_time;
		sim->valid_coders++;
	}
	if (!valid_sim)
		return (1);
	if (pthread_create(&sim->monitor, NULL, monitor_simulation, sim))
	{
		ft_error(2, "could not create monitor thread");
		valid_sim = false;
	}
	pthread_join(sim->monitor, NULL);
	return (0);
}

int	simulation_manager(t_args *args)
{
	t_simulation	*simulation;
	bool			valid_sim;

	simulation = malloc(sizeof(t_simulation));
	if (!simulation)
		return (1);
	if (!init_simulation(args, simulation))
	{
		free_simulation(simulation);
		return (printf("Simulation failed to initialize\n"), 1);
	}
	valid_sim = true;
	if (run_simulation(simulation, valid_sim))
	{
		free_simulation(simulation);
		return (printf("Simulation unsuccessful\n"), 1);
	}
	free_simulation(simulation);
	return (0);
}
