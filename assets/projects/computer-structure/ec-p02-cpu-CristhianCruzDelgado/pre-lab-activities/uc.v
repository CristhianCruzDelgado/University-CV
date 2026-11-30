module uc #(parameter delay = 1) (input wire q0, start, clk, output wire LoadQ, ShiftQ, ResetA, LoadA, Done);

reg [2:0] state, nextstate; //Variables for the current and next states

//State encoding
parameter S0 = 3'b000;  //constants that represent the states
parameter S1 = 3'b001;
parameter S2 = 3'b010;
parameter S3 = 3'b011;
parameter S4 = 3'b100;
parameter S5 = 3'b101;
parameter S6 = 3'b110;

//State register: takes the new state on every clock cycle
always @ (posedge clk, posedge start)
  if (start)
    state <= #delay S0;
  else
    state <= #delay nextstate;

//Transition function
always @(*)
  case (state)            //The assignments here could be blocking, because this models a combinational function
    S0: nextstate <= S1;
    S1: nextstate <= S2;
    S2: nextstate <= S3;
    S3: nextstate <= S4;
    S4: nextstate <= S5;
    S5: nextstate <= S6;
    S6: nextstate <= S6;
    default: nextstate <= S0;
  endcase

// Output function
assign LoadQ = (state == S0)? 1 : 0; //1 if the state is S0
assign ShiftQ = ((state == S2)|(state == S4))? 1:0;
assign ResetA = ((state == S0))? 1 : 0;
assign LoadA = (q0 & ((state == S1)|(state == S3)|(state == S5)))? 1 : 0;
assign Done = (state == S6) ? 1 : 0;

endmodule

