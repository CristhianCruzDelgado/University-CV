// Preprocessor that transforms the operands when needed. Inputs: two of 4 bits.
// Outputs: two of 4 bits

module preprocess(output wire [3:0] AMod, output wire [3:0] BMod, 
  input wire [3:0] A, input wire [3:0] B, input wire [2:0] Op);

    wire [3:0] zero_value = 4'b0000;
    wire [3:0] one_value = 4'b0001;
    wire [3:0] out_mux1, out_mux3;
    wire add1, op1_A, op2_B, cpl;

    assign add1 = Op[0];
    assign op1_A = Op[2] | ~Op[0] & Op[1];
    assign op2_B = Op[2] | ~Op[0] & Op[1];
    assign cpl = Op[0] & ~Op[1] & ~Op[2];

    mux2_1 mux1(out_mux1, zero_value, one_value, add1);
    mux2_1 mux2(AMod, out_mux1, A, op1_A);
    mux2_1 mux3(out_mux3, A, B, op2_B);

    compl1 cpl1(BMod, out_mux3, cpl);
endmodule