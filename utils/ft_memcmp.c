/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 16:39:30 by vhorel            #+#    #+#             */
/*   Updated: 2026/05/31 19:19:24 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tester.h"

int	ft_memcmp(const void *pointer1, const void *pointer2, size_t size)
{
	size_t	x;

	x = 0;
	while (x < size)
	{
		if (*(unsigned char *)pointer1 != *(unsigned char *)pointer2)
			return (*(unsigned char *)pointer1 - *(unsigned char *)pointer2);
		pointer1 = (unsigned char *)pointer1 + 1;
		pointer2 = (unsigned char *)pointer2 + 1;
		x++;
	}
	return (0);
}

/*
int	main(void)
{
	int	tab1[] = {48, 92, 38, 53, 73};
	int	tab2[] = {48, 92, 38, 53, 73};
	int	taille = sizeof(int) * 5;

	printf("%d\n", ft_memcmp(tab1, tab2, taille));
	return (0);
}
*/