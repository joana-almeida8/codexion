/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 19:42:21 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/31 21:17:25 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	ft_error(int code, char *message)
{
	char	*type;

	type = "";
	if (code == 1)
		type = "=== Parse Error ===";
	if (code == 2)
		type = "=== Simulation Error ===";
	fprintf(stderr, "\n%s\nError: %s\n\n", type, message);
	return ;
}
