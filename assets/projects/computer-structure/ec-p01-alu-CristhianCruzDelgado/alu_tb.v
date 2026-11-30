// Testbench for the alu module
// Build: iverilog -o alu_tb alu_tb.v alu.v cl.v compl1.v fa_v2.v mux2_1.v mux4_1.v preprocess.v sum4.v ul4.v
// Run: vvp alu_tb, then view the trace with: gtkwave alu.vcd

`timescale 1 ns / 10 ps // Directive that sets the simulation time unit and its precision

module alu_tb;
// Signal declarations
reg [2:0] t_Op;
reg t_cin;
reg [3:0] t_A, t_B; 
wire [3:0] t_R;
wire t_z, t_c, t_s;
integer errors;

// Error of any kind: result, zero line, sign and carry
reg error, error_R, error_z, error_s, error_c; 

// Instance of the module under test
alu mat(t_R, t_z, t_c, t_s, t_A, t_B, t_cin, t_Op);

initial
begin
	$dumpfile("alu.vcd");
	$dumpvars;

	errors = 0;
	
	t_Op = 3'b000;
	repeat(8)
	begin
		t_cin = 1'b0;
		repeat(2)
		begin
			t_A = 4'b0;
			repeat(16) 
			begin
				t_B = 4'b0;
				repeat(16) 
				begin
					#0.01 check;
					#9.99;
					t_B = t_B + 1;
				end
				t_A = t_A + 1;
			end
			t_cin = t_cin + 1;
		end
		t_Op = t_Op + 1;
	end
	$display("Found %d wrong operations", errors);
  	// end of simulation
  	$finish;
end

// Task that checks the results automatically
task check;
reg [4:0] expected_R;
reg expected_z, expected_c, expected_s;

begin
	$write("time=%0d A=%b B=%b c_in=%b OP=%b R=%b, Z=%b, C=%b, S=%b.", $time, t_A, t_B, t_cin, t_Op, t_R, t_z, t_c, t_s);
	case (t_Op)	
		3'b000: expected_R = t_A + t_cin;
		3'b001: expected_R = (t_A ^4'b1111) + 4'b0001 + t_cin;
		3'b010: expected_R = t_A + t_B + t_cin;
		3'b011: expected_R = t_A + 1 + t_cin;
		3'b100: expected_R = t_A & t_B;
		3'b101: expected_R = t_A | t_B;
		3'b110: expected_R = t_A ^ t_B;
		3'b111: expected_R[3:0] = ~t_A;
		default: $display("ERROR. Unexpected value for t_Op: %b", t_Op);
	endcase
	if (t_Op[2]) // If the operation is logical
	begin
		expected_c = 1'b0;
		expected_s = expected_R[3];
		error_s = 0;
	 	error_c = 0;
	end
	else
	begin
		expected_c = expected_R[4];
		expected_s = expected_R[3];
		error_s = (expected_s !== t_s);
	 	error_c = (expected_c !== t_c);
	end

	expected_z = ~| expected_R[3:0];
	// General error signals for the whole ALU
	error_R = (expected_R[3:0] !== t_R); 
	error_z = (expected_z !== t_z);
	error = error_R | error_z | error_s | error_c;
	if (error)
	begin
		errors = errors + 1;
		$display(" ---- ERROR");
		if (error_R)
			$display("\tExpected result %b, got %b", expected_R[3:0], t_R);
		if (error_z)
			$display("\tExpected zero flag %b, got %b", expected_z, t_z);
		if (error_s)
			$display("\tExpected sign flag %b, got %b", expected_s, t_s);
		if (error_c)
			$display("\tExpected carry flag %b, got %b", expected_c, t_c);
	end
	else
		$display(" ---- OK");
end
endtask
endmodule