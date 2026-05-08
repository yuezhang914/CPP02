/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Point.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 06:39:15 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/08 09:39:47 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Point.hpp"

Point::Point(void) : _x(0), _y(0)
{
}

Point::Point(float const x, float const y) : _x(x), _y(y)
{
}

Point::Point(Point const &other) : _x(other.getX()), _y(other.getY())
{
}

Point::~Point(void)
{
}

Point &Point::operator=(Point const &other)
{
	(void)other;
	return *this;
}

Fixed const &Point::getX(void) const
{
	return this->_x;
}

Fixed const &Point::getY(void) const
{
	return this->_y;
}

std::ostream &operator<<(std::ostream &output, Point const &point)
{
	output << point.getX() << ", " << point.getY();
	return output;
}
