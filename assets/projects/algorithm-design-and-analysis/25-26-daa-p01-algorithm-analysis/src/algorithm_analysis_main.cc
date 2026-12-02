/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Curso: 3º
 * Practice 01: Algorithm analysis
 * Autor: Cristhian Adoney Cruz Delgado
 * Correo: alu0101648293@ull.edu.es
 * Fecha: 03/02/2026
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try {

    validate_arg(argc, argv[1]);

    ProgramOptions program_options = {std::stoi(argv[1]), std::stoi(argv[2]), 
                                      std::stoi(argv[3]), std::stoi(argv[4]),
                                      std::stoi(argv[5])};

    validate(program_options);

    Matrix matrix_1, matrix_2;

    Create *random = new CreateRandom;

    matrix_1.set_generator(random);
    matrix_2.set_generator(random);

    matrix_1.generate(program_options.num_row_matrix_1, program_options.num_col_matrix_1);
    matrix_2.generate(program_options.num_row_matrix_2, program_options.num_col_matrix_2);

    MultiplicationStrategy *row = new MultiplicationStrategyRow, *col = new MultiplicationStrategyCol;

    // 1.

    matrix_1.set_strategy(row);

    std::cout << "Time of multiplication by row: " 
              << analysis_multiply(matrix_1, matrix_2, program_options.num_analysis_it)
              << " ns\n";

    // 2.
    
    matrix_1.set_strategy(col);

    std::cout << "Time of multiplication by col: " 
              << analysis_multiply(matrix_1, matrix_2, program_options.num_analysis_it)
              << " ns\n";

    delete random;
    delete row;
    delete col;

  } catch(const MyException& exception) {
    std::cerr << exception.what();
    return 1;
  } catch(...) {
    std::cerr << "\nerror: ???\n";
    return 1;
  }
  return 0;
}
