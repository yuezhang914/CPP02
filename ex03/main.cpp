/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 06:38:55 by yzhang2           #+#    #+#             */
/*   Updated: 2026/05/08 09:39:08 by yzhang2          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Point.hpp"
#include <iostream>

int main(void)
{
	Point a(0, 0);
	Point b(4, 1);
	Point c(2, 5);

	std::cout << "point (2, 2) inside triangle: " << bsp(a, b, c, Point(2, 2)) << std::endl;
	std::cout << "point (5, 5) inside triangle: " << bsp(a, b, c, Point(5, 5)) << std::endl;
	std::cout << "point (0, 0) inside triangle: " << bsp(a, b, c, Point(0, 0)) << std::endl;
	std::cout << "point (2, 0.5) inside triangle: " << bsp(a, b, c, Point(2, 0.5f)) << std::endl;

	return 0;
}
