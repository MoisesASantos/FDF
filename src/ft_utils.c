/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 11:48:43 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/07 11:48:52 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

double	ft_min(double a, double b)
{
	if (a >= b)
		return (a);
	else
		return (b);
}

int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}
