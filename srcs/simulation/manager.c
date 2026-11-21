/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manager.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 20:41:59 by jreis-de          #+#    #+#             */
/*   Updated: 2026/11/21 18:39:16 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

long    get_start_time(void)
{
    struct timeval  time;

    gettimeofday(&time, NULL);
    return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

int    run_simulation(t_simulation *sim)
{
    pthread_t   *coders;
    int         counter;

    counter = 0;
    sim->start_time = get_start_time();
    while (counter < sim->args->number_of_coders)
    {
        if (pthread_create(&coders[counter], NULL, coder_routine, &sim->coders[counter]) != 0)
        {
            ft_error(2, "could not create thread");
            return (1);
        }
        sim->coders[counter].start_time = sim->start_time;
        counter++;
    }
    pthread_create(&sim->monitor, NULL, monitor_simulation, (void *)sim);
    return (0);
}

int    simulation_manager(t_args *args)
{
    t_simulation    *simulation;

    simulation = malloc(sizeof(t_simulation));
    if (!simulation)
        return (1);
    if (init_simulation(args, simulation))
    {
        free_simulation(simulation);
        return (ft_error(2, "could not init simulation"), 1);
    }
    if (run_simulation(simulation))
    {
        free_simulation(simulation);
        return (ft_error(2, "simulation unsucessful"), 1);
    }
    free_simulation(simulation);
    return (0);
}
