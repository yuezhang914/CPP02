/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 06:35:52 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/07 12:39:59 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FIXED_HPP
#define FIXED_HPP

#include <cmath>
#include <iostream>

class Fixed
{
private:
	int _rawValue;
	static const int _fractionalBits = 8;

public:
	Fixed(void);
	Fixed(int const value);
	Fixed(float const value);
	Fixed(Fixed const &other);
	Fixed &operator=(Fixed const &other);
	~Fixed(void);

	int getRawBits(void) const;
	void setRawBits(int const rawValue);
	float toFloat(void) const;
	int toInt(void) const;
};

std::ostream &operator<<(std::ostream &output, Fixed const &number);

#endif
