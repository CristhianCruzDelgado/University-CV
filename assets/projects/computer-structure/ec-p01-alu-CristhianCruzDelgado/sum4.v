// 4-bit adder built from full adders. Inputs: two of 4 bits and one of 1 bit.
// Outputs: one of 4 bits and one of 1 bit

module sum4_v1(output wire[3:0] S, output wire c_out, 
  input wire[3:0] A, input wire[3:0] B, input wire c_in);

    wire carry1, carry2, carry3;
    
    fa_v2 fa1(carry1, S[0], A[0], B[0], c_in);
    fa_v2 fa2(carry2, S[1], A[1], B[1], carry1);
    fa_v2 fa3(carry3, S[2], A[2], B[2], carry2);
    fa_v2 fa4(c_out, S[3], A[3], B[3], carry3);
endmodule

// 4-bit adder built with the concatenation operator. Inputs: two of 4 bits and one of 1 bit.
// Outputs: one of 4 bits and one of 1 bit

module sum4_v2(output wire[3:0] S, output wire c_out, 
  input wire[3:0] A, input wire[3:0] B, input wire c_in);
  
    assign {c_out, S} = A + B + c_in;
endmodule