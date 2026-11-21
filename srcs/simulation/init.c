/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 20:42:27 by jreis-de          #+#    #+#             */
/*   Updated: 2026/11/21 18:48:04 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

t_coder    *init_coders(t_args *args, t_dongle *dongles)
{
    t_coder    *coders;
    int        i;

    coders = malloc(sizeof(t_coder) * args->number_of_coders);
    if (!coders)
        return (NULL);
    memset(coders, 0, sizeof(t_coder) * args->number_of_coders);
    i = 0;
    while (i < args->number_of_coders)
    {
        coders[i].id = i + 1;
        coders[i].state = WAITING;
        coders[i].left_dongle = &dongles[i];
        coders[i].right_dongle = &dongles[(i + 1) % args->number_of_coders];
        i++;
    }
    return (coders);
}

t_dongle    *init_dongles(t_args *args)
{
    t_dongle    *dongles;
    int         i;
    int         init_mutexes;

    dongles = malloc(sizeof(t_dongle) * args->number_of_coders);
	if (!dongles)
		return (NULL);
    memset(dongles, 0, sizeof(t_dongle) * args->number_of_coders);
	i = 0;
    init_mutexes = 0;
	while (i < args->number_of_coders)
	{
		dongles[i].id = i + 1;
		if (pthread_mutex_init(&dongles[i].mutex_dongle, NULL) != 0)
            break ;
        init_mutexes++;
		i++;
    }
    if (init_mutexes != args->number_of_coders)
    {
        cleanup_dongles(dongles, init_mutexes);
        return (NULL);
    }
    return (dongles);
}

t_simulation    *init_simulation(t_args *args, t_simulation *sim)
{
    memset(sim, 0, sizeof(t_simulation));
    sim->args = args;
    sim->dongles = init_dongles(args);
    if (!sim->dongles)
        return (NULL);
    sim->coders = init_coders(args, sim->dongles);
    if (!sim->coders)
        return (NULL);
    if (pthread_mutex_init(&sim->mutex_log, NULL) != 0)
        return (NULL);
    sim->mutex_log_initialized = true;
    return (sim);
}
