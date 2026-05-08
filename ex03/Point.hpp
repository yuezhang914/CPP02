/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Point.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 06:39:25 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/08 09:39:53 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef POINT_HPP
#define POINT_HPP

#include "Fixed.hpp"

class Point
{
private:
	Fixed const _x;
	Fixed const _y;

public:
	Point(void);
	Point(float const x, float const y);
	Point(Point const &other);
	~Point(void);

	Point &operator=(Point const &other);

	Fixed const &getX(void) const;
	Fixed const &getY(void) const;
};

std::ostream &operator<<(std::ostream &output, Point const &point);
bool bsp(Point const a, Point const b, Point const c, Point const point);

#endif
