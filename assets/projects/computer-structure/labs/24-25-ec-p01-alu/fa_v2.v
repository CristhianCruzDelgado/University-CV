// Full adder built with the concatenation operator. Inputs: three of 1 bit.
// Outputs: two of 1 bit

module fa_v2(output wire sum, output wire c_out, 
  input wire a, input wire b, input wire c_in);
  
    assign {c_out, sum} = a + b + c_in;
endmodule