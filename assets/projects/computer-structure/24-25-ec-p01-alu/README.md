# Lab 1: 4-bit ALU

Computer Structure, Universidad de La Laguna, 2024–2025.

A 4-bit arithmetic logic unit in Verilog with eight operations and zero, carry and sign flags. It is built from smaller modules: full adders, a 4-bit adder, logic cells, multiplexers, a one's complement unit and an operand preprocessor. `opcode-table.txt` lists the operations.

## Layout

- `alu.v`: the ALU, the top module.
- `preprocess.v`: chooses and transforms the operands for each operation.
- `sum4.v`, `fa_v2.v`: 4-bit adder and full adder.
- `ul4.v`, `cl.v`: logic unit and its 1-bit logic cell.
- `mux2_1.v`, `mux4_1.v`, `compl1.v`: multiplexers and one's complement.
- `alu_tb.v`: testbench that tries every operation with every input and counts the wrong results.

## Run

Requires [Icarus Verilog](https://steveicarus.github.io/iverilog/). From this folder:

```shell
iverilog -o alu_tb alu_tb.v alu.v preprocess.v sum4.v fa_v2.v ul4.v cl.v mux2_1.v mux4_1.v compl1.v
vvp alu_tb
```

The simulation prints every case and ends with the number of wrong operations. It also writes `alu.vcd`, which [GTKWave](https://gtkwave.sourceforge.net/) can open.
