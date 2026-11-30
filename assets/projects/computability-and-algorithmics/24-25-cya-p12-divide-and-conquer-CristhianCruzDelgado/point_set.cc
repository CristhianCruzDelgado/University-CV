/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 12: divide and conquer
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/12/2024
 * File point_set.h: implementation file.
 */

#include "point_set.h"

namespace QuickHull
{
    point_set::point_set(const CyA::point_vector &points) : CyA::point_vector(points)
    {
    }
    
    point_set::~point_set(void)
    {
    }

    void point_set::quickHull(void)
    {
        hull_.clear();
        CyA::point min_x_point; 
        CyA::point max_x_point;
        x_bounds(min_x_point, max_x_point);
        quickHull(CyA::line(min_x_point, max_x_point), CyA::side::LEFT);
        quickHull(CyA::line(min_x_point, max_x_point), CyA::side::RIGHT);
        // Remove duplicates
        std::sort(hull_.begin(), hull_.end());
        hull_.erase(std::unique(hull_.begin(), hull_.end()), hull_.end());
    }

    void point_set::write_hull(std::ostream &os) const
    {
        std::map<CyA::point, int> point_collection;
        os << "graph{" << std::endl << std::endl;

        for (size_t i = 0; i < size(); i++)
        {
            os << " " << i << " [pos = \" " << (*this)[i].first << "," << (*this)[i].second << "!\"]" << std::endl;
            point_collection.insert({(*this)[i], static_cast<int>(i)});
        }

        os << std::endl;

        // The hull is stored sorted by coordinates, so its points are put
        // back in polygon order, by angle around their centroid, to join them.
        CyA::point_vector polygon = hull_;
        double center_x = 0;
        double center_y = 0;

        for (const CyA::point &p : polygon)
        {
            center_x += p.first;
            center_y += p.second;
        }

        center_x /= polygon.size();
        center_y /= polygon.size();
        std::sort(polygon.begin(), polygon.end(), [center_x, center_y](const CyA::point &a, const CyA::point &b)
        {
            return atan2(a.second - center_y, a.first - center_x) < atan2(b.second - center_y, b.first - center_x);
        });

        for (size_t i = 0; i < polygon.size(); i++)
        {
            const CyA::point &next = polygon[(i + 1) % polygon.size()];
            os << " " << point_collection[polygon[i]] << " -- " << point_collection[next] << std::endl;
        }

        os << "}" << std::endl;
    }

    void point_set::write(std::ostream &os) const
    {
        for (const CyA::point &p : hull_)
        {
            os << std::fixed << std::setprecision(MAX_PREC) << "(" << std::setw(MAX_SZ) << p.first << ", " << std::setw(MAX_SZ) << p.second << ") " << std::endl;
        }
    }

    void point_set::quickHull(const CyA::line &l, int side)
    {
        CyA::point farthest;

        if (farthest_point(l, side, farthest))
        {
            quickHull(CyA::line(l.first, farthest), -find_side(CyA::line(l.first, farthest), l.second));
            quickHull(CyA::line(farthest, l.second), -find_side(CyA::line(farthest, l.second), l.first));
        }
        else
        {
            hull_.push_back(l.first);
            hull_.push_back(l.second);
        }
    }

    double point_set::distance(const CyA::line &l, const CyA::point &p) const
    {
        return fabs(point_2_line(l, p));
    }

    int point_set::find_side(const CyA::line &l, const CyA::point &p) const 
    {
        const double value = point_2_line(l, p);

        if (value > 0)
        {
            return CyA::side::RIGHT;
        }

        if (value < 0)
        {
            return CyA::side::LEFT;
        }

        return CyA::side::CENTER;
    }
    
    void point_set::x_bounds(CyA::point &min_x, CyA::point &max_x) const 
    {
        // Points are compared by x first and then by y, so ties are resolved.
        min_x = *std::min_element(begin(), end());
        max_x = *std::max_element(begin(), end());
    }

    double point_set::point_2_line(const CyA::line &l, const CyA::point &p) const
    {
        const CyA::point &p1 = l.first;
        const CyA::point &p2 = l.second;
        return (p.second - p1.second) * (p2.first - p1.first) - (p2.second - p1.second) * (p.first - p1.first);
    }

    bool point_set::farthest_point(const CyA::line &l, int side, CyA::point &farthest) const
    {
        farthest = CyA::point_vector::at(0);
        double max_dist = 0;
        bool found = false;

        for (const CyA::point &p : *this)
        {
            const double dist = distance(l, p);

            if (find_side(l, p) == side && dist > max_dist)
            {
                farthest = p;
                max_dist = dist;
                found = true;
            }
        }

        return found;
    }
}