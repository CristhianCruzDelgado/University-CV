//Miscellaneous components

// Register file with two outputs and one input
module regfile(output wire [7:0]  RD1, RD2,     // Register 1 and register 2
               input  wire        clk,          // clk
               input  wire        we3,          // ce
               input  wire [3:0]  RA1, RA2, WA3,// Selection of register 1, register 2 and the destination register
               input  wire [7:0]  WD3);         // Destination register data

  reg [7:0] R[0:15]; // Register file: 16 registers, 8 bits wide

  initial
  begin
    $readmemb("regfile.dat",R); // Initialises the registers from regfile.dat
                                // Register 0 is always zero
  end  
  
  // The destination register is written on the rising clock edge,
  // and register 1 and register 2 are read combinationally
  always @(posedge clk)
    if (we3) R[WA3] <= WD3;	
  
  assign RD1 = (RA1 != 0) ? R[RA1] : 0;
  assign RD2 = (RA2 != 0) ? R[RA2] : 0;
endmodule

// Simple adder
module sum(output wire [9:0] Y,     // Adder output
           input  wire [9:0] A, B); // Operands of the addition

  assign Y = A + B;
endmodule

// Register of configurable width that models the PC. Changes on every rising edge of the clock or of reset
module width_register #(parameter WIDTH = 8)
              (output reg  [WIDTH-1:0] Q,           // Register output
               input  wire             clk, reset,  // clk and reset
               input  wire [WIDTH-1:0] D);          // Register input

  always @(posedge clk, posedge reset)
    if (reset) Q <= 0;
    else       Q <= D;
endmodule

// Two-input, one-output multiplexer of configurable width. If the select signal "s" is 1, the output is d1; if it is 0, d0
module mux2 #(parameter WIDTH = 8)
             (output wire [WIDTH-1:0] Y,      // Multiplexer output
              input  wire [WIDTH-1:0] D0, D1, // Multiplexer inputs
              input  wire             s);     // Select

  assign Y = s ? D1 : D0; 
endmodule

//Flip-flop for the zero flag
//Synchronous D flip-flop with asynchronous edge-triggered reset and a load enable input
module ffd(input wire clk, reset, d, load, output reg q);
  always @(posedge clk, posedge reset)
    if (reset)
	    q <= 1'b0;
	  else
	    if (load)
	      q <= d;
endmodule 
