// A simple ALU that performs 8 different operations and returns the result, plus the zero flag
module alu(output reg [7:0] S,    // ALU output
           output reg zero,       // Zero flag
           input wire [7:0] A, B, // Operands
           input wire [2:0] Op    // Opcode
           );

always @(A, B, Op)
begin
  case (Op)              
    3'b000: S = A; 
    3'b001: S = ~A;
    3'b010: S = A + B;
    3'b011: S = A - B;
    3'b100: S = A & B;
    3'b101: S = A | B;
    3'b110: S = -A;
    3'b111: S = -B;
	  default: S = 'bx; // Unknown in any other case (x | z), in case the code is changed
  endcase
  // Zero flag calculation
  zero = ~(|S);   // The reduction operator |y ORs the bits of vector 'y' and returns a 1-bit result
end
	   
endmodule
