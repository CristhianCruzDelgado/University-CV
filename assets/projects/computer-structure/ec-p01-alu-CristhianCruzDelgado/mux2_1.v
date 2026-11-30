// Multiplexer. Inputs: two of 4 bits and one of 1 bit.
// Output: 4 bits

module mux2_1(output wire [3:0] Out, 
  input wire [3:0] A, input wire [3:0] B, input wire s);

	assign Out = s ? B : A;
endmodule