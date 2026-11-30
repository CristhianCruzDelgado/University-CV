// Single-cycle microcontroller without data memory
module microc(
    output wire [5:0] Opcode,                // Opcode
    output wire z,                           // Zero flag
    input wire clk, reset,                   // clk and reset
               s_inc, s_inm,                 // select
               we3, wez,                     // ce
    input wire [2:0] Op                      // Opcode ALU
);                    

wire [9:0] newPC, PC, nextPC;
wire [9:0] one = 10'b0000000001;

wire [15:0] DATA;
wire [9:0] DIR; 
assign DIR = DATA [9:0]; 
assign Opcode = DATA [15:10];
wire [3:0] sel_R1;
assign sel_R1 = DATA [3:0];
wire [3:0] sel_R2;
assign sel_R2 = DATA [7:4];
wire [3:0] sel_RD; 
assign sel_RD = DATA [11:8];
wire [7:0] RD_inm;
assign RD_inm = DATA [11:4];

wire z_flag;
wire [7:0] R1, R2, ALU_result, RD;

sum incPC(nextPC, one, PC);
mux2 #(10) PC_inc(newPC, DIR, nextPC, s_inc);
width_register #(10) PC_register(PC, clk, reset, newPC);

memprog memory(DATA, clk, PC);

regfile register_file(R1, R2, clk, we3, sel_R1, sel_R2, sel_RD, RD);
alu ALU(ALU_result, z_flag , R1, R2, Op);
ffd flipflop(clk, reset, z_flag, wez, z);
mux2 ld_inm(RD, ALU_result, RD_inm, s_inm);

endmodule
