// Logic cell built from logic gates and a mux4_1. Inputs: two of 1 bit.
// Output: 1 bit

module cl(output wire out, 
  input wire a, b, input wire [1:0] S);

    wire out_and, out_or, out_xor, out_not;

    and and1(out_and, a, b);
    or or1(out_or, a, b);
    xor xor1(out_xor, a, b);
    not not1(out_not, a);
    
    mux4_1 mux1(out, out_and, out_or, out_xor, out_not, S);
endmodule