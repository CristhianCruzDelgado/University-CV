module regA(input wire clk, ResetA, LoadA, input wire [3:0] inA, output wire [3:0] q);
//4-bit register A, supports loading inA and reset

ffdc ffa0(clk, ResetA, LoadA, inA[0], q[0]);
ffdc ffa1(clk, ResetA, LoadA, inA[1], q[1]);
ffdc ffa2(clk, ResetA, LoadA, inA[2], q[2]);
ffdc ffa3(clk, ResetA, LoadA, inA[3], q[3]);

endmodule
