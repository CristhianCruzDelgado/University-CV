# Lab: random counter

Electronic and Digital Systems, Universidad de La Laguna, 2023–2024.

A counter that runs through a random sequence, built in VHDL from D and T flip-flops and shown on a seven-segment display. It was simulated and then run on a Digilent Nexys A7 board, with a Xilinx Artix-7 FPGA.

## Layout

- `src/ffD_reset.vhd`, `src/ffD_preset.vhd`, `src/ffT_reset.vhd`: the flip-flops.
- `src/counter41.vhd`: the counter.
- `src/dec7seg.vhd`: the seven-segment decoder.
- `src/system41.vhd`: the whole system, and `src/system41_tb.vhd` its testbench.
- `random-counter-report.pdf`: report, in Spanish.
- `random-counter-nexys-a7-demo.mp4`: the counter running on the board.

## Run

Add `src/` to a Vivado project and run the behavioral simulation of the testbench, or synthesize the system for the Nexys A7 board.
