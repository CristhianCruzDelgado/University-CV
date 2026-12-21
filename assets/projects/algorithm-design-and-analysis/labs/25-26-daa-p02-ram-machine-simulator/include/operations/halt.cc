#include "halt.h"
#include "../ram/ram.h"

void Halt::execute(Ram& ram, const Operand* operand) const {
  ram.getControlUnit().setHalt();
}