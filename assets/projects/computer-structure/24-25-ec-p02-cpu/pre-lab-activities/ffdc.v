module ffdc #(parameter delay = 1)(input wire clk, reset, load, d, output reg q);
//asynchronous reset, synchronous load
always @(posedge clk, posedge reset)
  if (reset)
    q <= #delay 1'b0; //non-blocking assignment q=0
  else
    if (load)
      q <= #delay d; //non-blocking assignment q=d
endmodule
