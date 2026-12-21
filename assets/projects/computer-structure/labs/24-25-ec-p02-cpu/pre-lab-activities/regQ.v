module regQ (input wire [2:0] inQ, input wire LoadQ, ShiftQ, clk, reset, output wire [2:0] q);
//3-bit register Q, supports loading inQ, reset and shifting

assign enable = LoadQ | ShiftQ; //Loading or shifting enables the flip-flops to change
cdaff ff0(LoadQ, inQ[0], q[1], clk, reset, enable, q[0]);
cdaff ff1(LoadQ, inQ[1], q[2], clk, reset, enable, q[1]);
cdaff ff2(LoadQ, inQ[2], 1'b0, clk, reset, enable, q[2]); //a zero enters on the shift
endmodule

//Flip-flop with an input mux to accept two possible inputs
module cdaff (input wire selc_d, inp_c, inp_d, clk, reset, load, output wire q);
wire inp;
ffdc ff0(clk, reset, load, inp, q);
mux2_1_i1 mux0(inp, inp_d, inp_c, selc_d);
endmodule

//Two-input 1-bit mux built from gates
module mux2_1_i1(output wire out, input wire a, b, s);
//Internal connections
wire  s_n, sa, sb;	   
//Gate instances and their connections
not inv1 (s_n, s);
and and1 (sa, a, s_n);
and and2 (sb, b, s);
or or1 (out, sa, sb);
endmodule
