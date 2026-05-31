/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/01 20:52:36 by victor            #+#    #+#             */
/*   Updated: 2026/05/31 19:14:30 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tester.h"

void	ft_putnbr_fd(int n, int fd)
{
	long	nbr;
	char	chr;

	nbr = n;
	if (nbr < 0)
	{
		write(fd, "-", 1);
		nbr *= -1;
	}
	if (nbr >= 10)
		ft_putnbr_fd(nbr / 10, fd);
	nbr %= 10;
	chr = nbr + '0';
	write(fd, &chr, 1);
	return ;
}

/*
int	main(void)
{
	int	n;

	n = 566;
	ft_putnbr_fd(n, 1);
	return (0);
}
*/