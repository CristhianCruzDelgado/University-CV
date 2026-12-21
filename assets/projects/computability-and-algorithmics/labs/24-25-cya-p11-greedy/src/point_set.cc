/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 11: greedy
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/12/2024
 * File point_set.h: implementation file.
 */

#include "point_set.h"

namespace EMST 
{
    point_set::point_set(const CyA::point_vector &points) : CyA::point_vector(points) 
    {
    }
    
    point_set::~point_set(void)
    {
    }

// Definition of Kruskal's algorithm:
//     Create a forest ( F ) where each vertex of the graph is a separate tree.
//     Create a sorted set ( S ) that contains every edge of the graph.
//     While ( S ) is not empty and ( F ) does not yet span the whole graph:
//     Remove an edge with the minimum weight from ( S ).
//     If the removed edge connects two different trees, add it to the forest ( F ), joining the two trees into one.
// When the algorithm ends, the forest is a minimum spanning forest of the graph. If the graph is connected, the forest has a single component and forms a minimum spanning tree.

// Completing the definition:
//     During the process, the algorithm makes sure that adding a new edge forms no cycle, because it only joins separate trees.
//     The algorithm stops when every edge has been examined or when the forest ( F ) spans every vertex of the graph.
//     The efficiency of the algorithm depends on the method used to select the minimum-weight edge and to check the connection between trees in the forest.

    void point_set::EMST(void)
    {
        // Create a sorted set ( wt ) that contains every edge of the graph.
        CyA::weigthed_tree wt;
        compute_weigthed_tree(wt);

        // Create a forest ( f ) where each vertex of the graph is a separate tree.
        EMST::forest f;

        for (const CyA::point &p : *this)
        {
            EMST::sub_tree st;
            st.add_point(p);
            f.push_back(st);
        }

        // While ( wt ) is not empty and ( f ) does not yet span the whole graph:
        // Remove an edge with the minimum weight from ( wt ).
        for (const CyA::weigthed_arc &a : wt)
        {
            // If the removed edge connects two different trees, add it to the forest ( f ), joining the two trees into one.
            int i, j;
            find_incident_subtrees(f, a.second, i, j);

            if (i != j)
            {
                merge_subtrees(f, a.second, i, j);
            }
        }

        emst_ = f[0].get_arcs();
    }

    void point_set::write_tree(std::ostream& os) const 
    {
        std::map<CyA::point, int> point_collection;
        os << "graph{" << std::endl << std::endl;

        for (int i = 0; i < size(); i++) 
        {
            os << " " << i << " [pos = \" " << (*this)[i].first << "," << (*this)[i].second << "!\"]" << std::endl;
            point_collection.insert({(*this)[i], i});
        }

        os << std::endl;

        for (const CyA::arc& a : emst_) 
        {
            os << " " << point_collection[a.first] << " -- " << point_collection[a.second] << std::endl;
        }
        
        os << "}" << std::endl;
    }

    void point_set::write(std::ostream& os) const 
    {
        for (const CyA::arc& a : emst_)
        {
            os << "(" << a.first << ") -> (" << a.second << ")" << std::endl;
        }
        
        os << std::endl << std::fixed << std::setprecision(2) << compute_cost() << std::endl;
    }

    void point_set::compute_weigthed_tree(CyA::weigthed_tree &wt) const
    {
        wt.clear();
        const int n = size();

        for (int i = 0; i < n - 1; ++i)
        {
            const CyA::point &p_i = (*this)[i];

            for (int j = i + 1; j < n; ++j)
            {
                const CyA::point &p_j = (*this)[j];
                const double dist = euclidean_distance(std::make_pair(p_i, p_j));
                wt.push_back(std::make_pair(dist, std::make_pair(p_i, p_j)));
            }
        }

        std::sort(wt.begin(), wt.end());
    }

    void point_set::find_incident_subtrees(const EMST::forest& f,
                                           const CyA::arc& a, int& i, int& j) const 
    {
        i = j = 0;

        for (int k = 0; k < f.size(); k++) 
        {
            const EMST::sub_tree& st = f[k];
            if (st.contains(a.first))
            {
                i = k;
            }

            if (st.contains(a.second))
            {
                j = k;
            }

            if (i != 0 && j != 0) 
            {
                break;
            }
        }
    }
    
    void point_set::merge_subtrees(EMST::forest& f, 
                                   const CyA::arc& a, int i, int j) const 
    {
        if (j < i)
        {
            std::swap(i, j);
        }

        f[i].merge(f[j], std::make_pair(euclidean_distance(a), a));
        f.erase(f.begin() + j);
    }

    double point_set::compute_cost(void) const 
    { 
        double total = 0.0;

        for (const CyA::arc& a : emst_) 
        {
            total += euclidean_distance(a);
        }

        return total; 
    }

    double point_set::euclidean_distance(const CyA::arc& a) const 
    {
        return std::sqrt(std::pow(a.first.first - a.second.first, 2) + std::pow(a.first.second - a.second.second, 2));
    }
} 