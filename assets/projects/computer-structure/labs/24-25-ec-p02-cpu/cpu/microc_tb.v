`timescale 1 ns / 10 ps
module microc_tb;

// Variable declarations
wire [5:0] Opcode;         // Opcode
wire z;                    // Zero flag
reg clk, reset,            // clk and reset
    s_inc, s_inm,          // select
    we3, wez;              // ce
reg [2:0] Op;              // Opcode ALU

// Datapath instance
microc microc(Opcode, z, clk, reset, s_inc, s_inm, we3, wez, Op);

// clk clock generation
always
begin
  clk = 1;
  #10;
  clk = 0;
  #10;
end

// Reset and setup of the testbench outputs
initial
begin
  $dumpfile("cpu_tb.vcd");
  $dumpvars;

  s_inc = 1'bx;
  s_inm = 1'bx;
  we3 = 1'bx;
  wez = 1'bx;
  Op = 3'bxxx;

  reset = 1;
  #5;
  reset = 0;
  #5;

  s_inc = 1'b0;
  s_inm = 1'b0;
  we3 = 1'b0;
  wez = 1'b0;
  Op = 3'b000;
end

// Block that simulates the control signals for each cycle
initial
begin
  // delays and signals to run the first instruction (cycle 1)
  // Opcode = 6'b010000; // unconditional jump
  s_inc = #10 0;
  s_inm = 0;
  we3 = 0;
  wez = 0;
  Op = 3'b000;
  #10;
  // delays and signals to run the next instruction (cycle 2)
  // Opcode = 6'b000100; // load immediate
  s_inc = #10 1;
  s_inm = 1;
  we3 = 1;
  wez = 0;
  Op = 3'b000;
  #10;
  // delays and signals to run the next instruction (cycle 3)
  // Opcode = 6'b000100; // load immediate
  s_inc = #10 1;
  s_inm = 1;
  we3 = 1;
  wez = 0;
  Op = 3'b000;
  #10;
  // delays and signals to run the next instruction (cycle 4)
  // Opcode = 6'b000100; // load immediate
  s_inc = #10 1;
  s_inm = 1;
  we3 = 1;
  wez = 0;
  Op = 3'b000;
  #10;
  // delays and signals to run the next instruction (cycle 5)
  // Opcode = 6'b000100; // load immediate
  s_inc = #10 1;
  s_inm = 1;
  we3 = 1;
  wez = 0;
  Op = 3'b000;
  #10;
  // delays and signals to run the next instruction (cycle 6)
  // Opcode = 6'b101000; // add
  s_inc = #10 1;
  s_inm = 0;
  we3 = 1;
  wez = 1;
  Op = 3'b010;
  #10;
  // delays and signals to run the next instruction (cycle 7)
  // Opcode = 6'b101100; // subtract
  s_inc = #10 1;
  s_inm = 0;
  we3 = 1;
  wez = 1;
  Op = 3'b011;
  #10;
  // delays and signals to run the next instruction (cycle 8)
  // Opcode = 6'b010010; // conditional jump
  if (z)
    s_inc = #10 0;
  else
    s_inc = #10 1;
  s_inm = 0;
  we3 = 0;
  wez = 0;
  Op = 3'b000;
  #10;
  // delays and signals to run the next instruction (cycle 9)
  // Opcode = 6'b101000; // add
  s_inc = #10 1;
  s_inm = 0;
  we3 = 1;
  wez = 1;
  Op = 3'b010;
  #10;
  // delays and signals to run the next instruction (cycle 10)
  // Opcode = 6'b101100; // subtract
  s_inc = #10 1;
  s_inm = 0;
  we3 = 1;
  wez = 1;
  Op = 3'b011;
  #10;
  // delays and signals to run the next instruction (cycle 11)
  // Opcode = 6'b010010; // conditional jump
  if (z)
    s_inc = #10 0;
  else
    s_inc = #10 1;
  s_inm = 0;
  we3 = 0;
  wez = 0;
  Op = 3'b000;
  #10;
  // delays and signals to run the first instruction (cycle 12)
  // Opcode = 6'b010000; // unconditional jump (fill cycles 13/14)
  s_inc = #10 0;
  s_inm = 0;
  we3 = 0;
  wez = 0;
  Op = 3'b000;
  #10;
  // Opcode = 6'b010000; // unconditional jump (fill cycles 13/14)
  s_inc = #10 0;
  s_inm = 0;
  we3 = 0;
  wez = 0;
  Op = 3'b000;
  #10;
  // Opcode = 6'b010000; // unconditional jump (fill cycles 13/14)
  s_inc = #10 0;
  s_inm = 0;
  we3 = 0;
  wez = 0;
  Op = 3'b000;
  #10;
  $finish;
end

endmodule
