/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 12: divide and conquer
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/12/2024
 * File point_set.h: declaration file.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <utility>

#include "point_types.h"

namespace QuickHull
{
    class point_set : public CyA::point_vector
    {
    private:
        CyA::point_vector hull_;

    public:
        point_set(const CyA::point_vector &points); // Constructor
        ~point_set(void); // Destructor

        void quickHull(void); // Implemented

        void write_hull(std::ostream &os) const; // .dot output
        void write(std::ostream &os) const; // .txt output

        inline const CyA::point_vector& get_hull(void) const { return hull_; } // Getter
        inline const CyA::point_vector& get_points(void) const { return *this; } // Getter

    private:
        void quickHull(const CyA::line &l, int side); // Implemented

        double distance(const CyA::line &l, const CyA::point &p) const; // Implemented
        int find_side(const CyA::line &l, const CyA::point &p) const; // Implemented
        void x_bounds(CyA::point &min_x, CyA::point &max_x) const; // Implemented
        double point_2_line(const CyA::line &l, const CyA::point &p) const; // Implemented
        bool farthest_point(const CyA::line &l, int side, CyA::point &farthest) const; // Implemented
    };
}