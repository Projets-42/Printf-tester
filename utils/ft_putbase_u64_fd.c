/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putbase_u64_fd.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 13:01:19 by victor            #+#    #+#             */
/*   Updated: 2026/05/31 19:24:13 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tester.h"

void	ft_putbase_u64_fd(uint64_t u64, int base, char *set, int fd)
{
	if (base < 2)
		return ;
	if (u64 > (uint64_t)base - 1)
		ft_putbase_u64_fd(u64 / base, base, set, fd);
	write(fd, set + (u64 % base), 1);
	return ;
}
