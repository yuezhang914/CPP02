/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 06:38:27 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/08 09:39:32 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

Fixed::Fixed(void) : _rawValue(0)
{
}

Fixed::Fixed(int const value)
{
	this->_rawValue = value << Fixed::_fractionalBits;
}

Fixed::Fixed(float const value)
{
	this->_rawValue = static_cast<int>(roundf(value * (1 << Fixed::_fractionalBits)));
}

Fixed::Fixed(Fixed const &other) : _rawValue(0)
{
	*this = other;
}

Fixed::~Fixed(void)
{
}

Fixed &Fixed::operator=(Fixed const &other)
{
	if (this != &other)
		this->_rawValue = other.getRawBits();
	return *this;
}

bool Fixed::operator>(Fixed const &other) const
{
	return this->_rawValue > other.getRawBits();
}

bool Fixed::operator<(Fixed const &other) const
{
	return this->_rawValue < other.getRawBits();
}

bool Fixed::operator>=(Fixed const &other) const
{
	return this->_rawValue >= other.getRawBits();
}

bool Fixed::operator<=(Fixed const &other) const
{
	return this->_rawValue <= other.getRawBits();
}

bool Fixed::operator==(Fixed const &other) const
{
	return this->_rawValue == other.getRawBits();
}

bool Fixed::operator!=(Fixed const &other) const
{
	return this->_rawValue != other.getRawBits();
}

Fixed Fixed::operator+(Fixed const &other) const
{
	Fixed result;

	result.setRawBits(this->_rawValue + other.getRawBits());
	return result;
}

Fixed Fixed::operator-(Fixed const &other) const
{
	Fixed result;

	result.setRawBits(this->_rawValue - other.getRawBits());
	return result;
}

Fixed Fixed::operator*(Fixed const &other) const
{
	return Fixed(this->toFloat() * other.toFloat());
}

Fixed Fixed::operator/(Fixed const &other) const
{
	return Fixed(this->toFloat() / other.toFloat());
}

Fixed &Fixed::operator++(void)
{
	this->_rawValue += 1;
	return *this;
}

Fixed Fixed::operator++(int)
{
	Fixed oldValue(*this);

	this->_rawValue += 1;
	return oldValue;
}

Fixed &Fixed::operator--(void)
{
	this->_rawValue -= 1;
	return *this;
}

Fixed Fixed::operator--(int)
{
	Fixed oldValue(*this);

	this->_rawValue -= 1;
	return oldValue;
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

Fixed &Fixed::min(Fixed &first, Fixed &second)
{
	if (first < second)
		return first;
	return second;
}

Fixed const &Fixed::min(Fixed const &first, Fixed const &second)
{
	if (first < second)
		return first;
	return second;
}

Fixed &Fixed::max(Fixed &first, Fixed &second)
{
	if (first > second)
		return first;
	return second;
}

Fixed const &Fixed::max(Fixed const &first, Fixed const &second)
{
	if (first > second)
		return first;
	return second;
}

std::ostream &operator<<(std::ostream &output, Fixed const &number)
{
	output << number.toFloat();
	return output;
}
