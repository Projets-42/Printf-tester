/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 18:56:49 by victor            #+#    #+#             */
/*   Updated: 2026/05/31 19:16:58 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tester.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	x;

	if (n == 0)
		return (0);
	x = 0;
	while (*s1 && *s2 && x < n - 1)
	{
		if (*s1 != *s2)
			return ((unsigned char)*s1 - (unsigned char)*s2);
		s1++;
		s2++;
		x++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

/*
int	main(void)
{
	char	tab1[] = "Bonj";
	char	tab2[] = "Bonjfzefzd";
	int		x;

	x = 4;
	printf("%d\n", ft_strncmp(tab1, tab2, x));
	return (0);
}
*/