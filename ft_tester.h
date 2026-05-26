/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tester.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 19:03:11 by victor            #+#    #+#             */
/*   Updated: 2026/05/26 14:47:51 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_TESTER_H
# define FT_TESTER_H

# include <stdio.h>
# include <unistd.h>
# include <stdarg.h>
# include <fcntl.h>
# include <stdint.h>
# include <limits.h>

typedef struct s_tester_format
{
	int		width_is_star;
	int		star_width;
	int		precision_is_star;
	int		star_precision;
	char	specifier;
}	t_tester_format;

int			ft_vprintf(const char *format, va_list *arg);

int			ft_tester(char type_test, const char *format, ...);

const char	*ft_parse_tester_format(const char *format,
				t_tester_format *frm, va_list *arg);

void		ft_putbuffer_fd(char *buffer, int size, int fd);

void		ft_test_c(void);
void		ft_test_s(void);
void		ft_test_p(void);
void		ft_test_d(void);
void		ft_test_i(void);
void		ft_test_u(void);
void		ft_test_x(void);
void		ft_test_xx(void);
void		ft_test_f(void);
void		ft_test_percent(void);

#endif
