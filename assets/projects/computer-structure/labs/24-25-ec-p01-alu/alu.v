// Arithmetic logic unit that implements every operation on A and B. Inputs: two of 4 bits and one of 1 bit.
// Output: 4 bits, plus the zero, carry and sign flags

module alu(output wire [3:0] R, output wire zero, output wire carry, output wire sign, 
  input wire [3:0] A, input wire [3:0] B, input wire c_in, input wire [2:0] Op);

    wire [3:0] AMod, BMod, out_sum4, out_ul4;

    preprocess preprocess(AMod, BMod, A, B, Op);
    sum4_v2 sum4(out_sum4, carry, AMod, BMod, c_in);
    ul4 ul4(out_ul4, AMod, BMod, Op[1:0]);
    mux2_1 mux(R, out_sum4, out_ul4, Op[2]);

    assign zero = (R == 4'b0000);
    assign sign = R[3];
endmodule