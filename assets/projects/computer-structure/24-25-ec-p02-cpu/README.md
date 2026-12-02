# Lab 2: single-cycle microcontroller

Computer Structure, Universidad de La Laguna, 2024–2025.

A single-cycle microcontroller in Verilog, without data memory: a datapath with a register file, an ALU, a program counter and a program memory. The testbench plays the role of the control unit: it sets the control signals of each cycle. The sample program in `cpu/progfile.dat` adds 4 to a register in a loop.

## Layout

- `cpu/microc.v`: the microcontroller datapath.
- `cpu/alu.v`, `cpu/components.v`: the ALU and the other components (register file, adder, registers, multiplexers and flip-flop).
- `cpu/memprog.v`: program memory, loaded from `cpu/progfile.dat`.
- `cpu/regfile.dat`: initial values of the registers.
- `cpu/microc_tb.v`: testbench that runs the sample program. `cpu/cpu_tb.gtkw` saves the GTKWave view of its signals.
- `microcontroller-simulation-gtkwave.png`: the simulation in GTKWave.
- `pre-lab-activities/`: preparatory exercises: registers, a flip-flop, a carry-lookahead adder and a counter with its control unit.

## Run

Requires [Icarus Verilog](https://steveicarus.github.io/iverilog/) and [GTKWave](https://gtkwave.sourceforge.net/). From the `cpu/` folder, so the simulation finds the `.dat` files:

```shell
iverilog -o microc_tb microc_tb.v microc.v alu.v components.v memprog.v
vvp microc_tb
gtkwave cpu_tb.vcd cpu_tb.gtkw
```
