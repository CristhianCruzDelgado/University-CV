//4-bit carry-lookahead adder; the carries are also output so they can be checked
module sum4(output wire[3:0] S, output wire[4:1] C, output wire c_out, input wire[3:0] A, input wire[3:0] B, input wire c_in);
//contents
wire c1, c2, c3, c4;
//wire[4:1] C;
cla_4 cla(C[4:1], {g3, g2, g1, g0}, {p3, p2, p1, p0}, c_in);
fa_v3 fa0(S[0], c1, p0, g0, A[0], B[0], c_in);
fa_v3 fa1(S[1], c2, p1, g1, A[1], B[1], C[1]);
fa_v3 fa2(S[2], c3, p2, g2, A[2], B[2], C[2]);
fa_v3 fa3(S[3], c4, p3, g3, A[3], B[3], C[3]);
assign c_out = C[4];
endmodule

//Full adder with three 1-bit inputs, built from half adders with delay, with p and g outputs
module fa_v3(output wire sum, output wire c_out, output wire p, output wire g, input wire a, input wire b, input wire c_in);
//Internal connections:
wire sum_par, carry1, carry2;   //the partial sum before adding the input carry, and the carries of the two half adders
//Internal structure: gate instances and their connections
ha_vr ha1(sum_par, carry1, a,    b     );  //Adds a and b and produces the partial sum and carry
ha_vr ha2(sum,     carry2, c_in, sum_par);  //Adds the input carry to the previous partial sum and produces the output sum
or or1(c_out, carry1, carry2); //ORs the carries of the half adders to give the output carry; the output is instantaneous with respect to the inputs
or or2(p, a, b); //generates p, the signal that propagates the previous carry
and and1(g, a, b); //generates g, the signal that generates a carry in the current stage
endmodule

//Half adder with two 1-bit inputs, built from gates
module ha_vr(output wire sum, carry, input wire a, b);
//Internal structure: gate instances and their connections, with delays
xor #1 xor1(sum, a, b); //the delay goes between the module name (primitive modules only) and the instance name
and #1 and1(carry, a, b);
endmodule

//4-bit carry-lookahead block, based on the pi and gi signals of each bit
module cla_4(output wire[4:1] C, input wire[3:0] G, input wire[3:0] P, input wire c_in);
assign C[1] = G[0] | (P[0] & c_in);
assign C[2] = G[1] | (P[1] & G[0]) | (P[1] & P[0] & c_in);
assign C[3] = G[2] | (P[2] & G[1]) | (P[2] & P[1] & G[0]) | (P[2] & P[1] & P[0] & c_in);
assign C[4] = G[3] | (P[3] & G[2]) | (P[3] & P[2] & G[1]) | (P[3] & P[2] & P[1] & G[0]) | (P[3] & P[2] & P[1] & P[0] & c_in);
endmodule


