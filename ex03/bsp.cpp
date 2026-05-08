/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bsp.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 06:38:14 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/08 09:40:02 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Point.hpp"

static Fixed getAreaSign(Point const &first, Point const &second, Point const &third)
{
	Fixed firstPart;
	Fixed secondPart;

	firstPart = (second.getX() - first.getX()) * (third.getY() - first.getY());
	secondPart = (second.getY() - first.getY()) * (third.getX() - first.getX());
	return firstPart - secondPart;
}

bool bsp(Point const a, Point const b, Point const c, Point const point)
{
	Fixed firstSign;
	Fixed secondSign;
	Fixed thirdSign;
	bool hasPositive;
	bool hasNegative;

	firstSign = getAreaSign(a, b, point);
	secondSign = getAreaSign(b, c, point);
	thirdSign = getAreaSign(c, a, point);
	if (firstSign == Fixed(0) || secondSign == Fixed(0) || thirdSign == Fixed(0))
		return false;
	hasPositive = firstSign > Fixed(0) || secondSign > Fixed(0) || thirdSign > Fixed(0);
	hasNegative = firstSign < Fixed(0) || secondSign < Fixed(0) || thirdSign < Fixed(0);
	return !(hasPositive && hasNegative);
}
