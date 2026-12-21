/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 12: divide and conquer
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/12/2024
 * File p12_divide_conquer.cc: client program.
 */

#include "point_set.h"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) 
{
    bool option_d = false;

    if (argc == 3 && std::string(argv[1]) == "-d")
    {
        option_d = true;
    } 
    else if (argc != 1) 
    {
        std::cerr << "Invalid arguments for " << argv[0] << std::endl;
        std::cerr << "Correct usage: " << argv[0] << " [-d file.dot]" << std::endl;
        return -1;
    }

    std::cout << "Enter the points: " << std::endl;
    CyA::point_vector points;

    if (!(std::cin >> points))
    {
        std::cerr << "Error reading the points" << std::endl;
        return -1;        
    }

    if (points.empty())
    {
        std::cerr << "Error reading the points" << std::endl;
        return -1;        
    }

    QuickHull::point_set hull(points);
    hull.quickHull();
    hull.write(std::cout);

    if (option_d)
    {
        std::ofstream output_file(argv[2]);

        if (!output_file) 
        {
            std::cerr << "Error opening " << argv[2] << std::endl;
            return -1;
        }

        hull.write_hull(output_file);
    } 

    return 0;
}