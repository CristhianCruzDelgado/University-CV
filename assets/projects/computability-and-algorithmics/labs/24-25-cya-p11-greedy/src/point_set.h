/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 11: greedy
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/12/2024
 * File point_set.h: declaration file.
 */

#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>

#include "point_types.h"
#include "sub_tree.h"

namespace EMST 
{
    class point_set : public CyA::point_vector
    {
    private:
        CyA::tree emst_;

    public:
        point_set(const CyA::point_vector &points); // Constructor
        ~point_set(void); // Destructor

        void EMST(void); // Implemented

        void write_tree(std::ostream &os) const; // .dot output
        void write(std::ostream &os) const; // .txt output

        inline const CyA::tree& get_tree(void) const { return emst_; } // Getter
        inline const CyA::point_vector& get_points(void) const { return *this; } // Getter
        inline const double get_cost(void) const { return compute_cost(); } // Getter

    private:
        void compute_weigthed_tree(CyA::weigthed_tree &wt) const; // Implemented 
        void find_incident_subtrees(const EMST::forest& f, const CyA::arc &a, int& i, int& j) const; // Implemented
        void merge_subtrees(EMST::forest& f, const CyA::arc &a, int i, int j) const; // Implemented

        double compute_cost(void) const; // Implemented

        double euclidean_distance(const CyA::arc& a) const; // Implemented
    };
}