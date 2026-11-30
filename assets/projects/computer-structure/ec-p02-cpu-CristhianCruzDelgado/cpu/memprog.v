//Program memory: initialised once and never modified

module memprog(output wire [15:0] Data,     // Data read from memory
               input  wire clk,             // clk
               input  wire [9:0] Address);  // Memory address being accessed

  reg [15:0] Mem[0:1023]; // Memory: 1024 words, 16 bits wide

  initial
  begin
    $readmemb("progfile.dat", Mem); // Initialises the memory from progfile.dat
  end
  assign Data = Mem[Address];
endmodule


