/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isspecifier.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 12:28:27 by victor            #+#    #+#             */
/*   Updated: 2026/05/31 19:26:58 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tester.h"

int	ft_isspecifier(char chr)
{
	if (chr == 'c' || chr == 's' || chr == 'p'
		|| chr == 'd' || chr == 'i' || chr == 'u'
		|| chr == 'x' || chr == 'X' || chr == 'f'
		|| chr == '%')
		return (1);
	else
		return (0);
}
