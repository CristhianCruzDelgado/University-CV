/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 11: greedy
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/12/2024
 * File point_types.h: declaration file.
 */

#pragma once

#include <iomanip>
#include <iostream>
#include <set>
#include <utility>
#include <vector>

#define MAX_SZ 3
#define MAX_PREC 0

namespace CyA
{
    typedef std::pair<double, double> point;
    typedef std::vector<point> point_vector; // points
    typedef std::set<point> point_collection;

    typedef std::pair<point, point> arc;
    typedef std::vector<arc> tree; // arcs

    typedef std::pair<double, arc> weigthed_arc;
    typedef std::vector<weigthed_arc> weigthed_tree; // weigthed_arcs
}

std::ostream& operator<<(std::ostream& os, const CyA::point_vector& ps);
std::ostream& operator<<(std::ostream& os, const CyA::point& ps);

std::istream& operator>>(std::istream& is, CyA::point_vector& ps);
std::istream& operator>>(std::istream& is, CyA::point& ps);