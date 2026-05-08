/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 06:35:38 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/08 10:29:33 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

Fixed::Fixed(void) : _rawValue(0)
{
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(int const value)
{
	std::cout << "Int constructor called" << std::endl;
	this->_rawValue = value << Fixed::_fractionalBits;
}

Fixed::Fixed(float const value)
{
	std::cout << "Float constructor called" << std::endl;
	this->_rawValue = static_cast<int>(roundf(value * (1 << Fixed::_fractionalBits)));
}

Fixed::Fixed(Fixed const &other) : _rawValue(0)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed &Fixed::operator=(Fixed const &other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		this->_rawValue = other.getRawBits();
	return *this;
}

Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits(void) const
{
	return this->_rawValue;
}

void Fixed::setRawBits(int const rawValue)
{
	this->_rawValue = rawValue;
}

float Fixed::toFloat(void) const
{
	return static_cast<float>(this->_rawValue) / (1 << Fixed::_fractionalBits);
}

int Fixed::toInt(void) const
{
	return this->_rawValue >> Fixed::_fractionalBits;
}

std::ostream &operator<<(std::ostream &output, Fixed const &number)
{
	output << number.toFloat();
	return output;
}
