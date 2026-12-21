// Ones' complement operator. Inputs: one of 4 bits and one of 1 bit.
// Output: 4 bits

module compl1(output wire [3:0] Out, 
  input wire [3:0] Inp, input wire cpl);
  
    assign Out = cpl ? ~Inp : Inp;
endmodule