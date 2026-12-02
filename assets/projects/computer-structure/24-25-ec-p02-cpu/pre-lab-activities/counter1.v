module counter1(input wire [2:0] Value, input wire start, clk, output wire [3:0] Count, output wire done);

wire ResetA, LoadA, LoadQ, ShiftQ;
wire [3:0] InA, OutA;
wire [2:0] OutQ;

assign Count = OutA; //To produce wire-type outputs

sum4 sum(InA,,, OutA, 4'b001, 1'b0); //Carries left unconnected, the input carry set to 0
regA A(clk, ResetA, LoadA, InA, OutA);
uc uc0(OutQ[0], start, clk, LoadQ, ShiftQ, ResetA, LoadA, done);
regQ Q(Value, LoadQ, ShiftQ, clk, 1'b0, OutQ); //the reset is disabled, because loading Value initialises the register

endmodule
