#include "load.h"
#include "../ram/ram.h"
#include "../operands/operand.h"

void Load::execute(Ram& ram, const Operand* operand) const {
  int value = operand->getOperand(ram);
  ram.getProgramData()[0] = value;
  ram.getControlUnit().incrementPC();
}