nRow = 3
nCol = 5

#List of variables
# - integer
#s0 --- value
# - address
#s1 --- first element of the matrix
# - iteration variables
#s2 --- f
#s3 --- c
# - constants
#s4 --- number of rows
#s5 --- number of columns
# - product of the iteration variables
#t0 --- index

    .data
matrix: .word   11,12,13,14,15,21,22,23,24,25,31,32,33,34,35

str_value:  .asciiz "\nmat["  << f << "," << c << "] = "
str_end:    .asciiz "\nEnd of program\n"
    .text
# ___1___
# int main() {
main:
#   int numRows = 3;
    li $s4,nRow
#   int numCol = 5;
    li $s5,nCol
#   int mat[numRows][numCol] = {
#     { 11, 12, 13, 14, 15},
#     { 21, 22, 23, 24, 25},
#     { 31, 32, 33, 34, 35},
#   };
    la $s1,matrix

    move $s2,$zero
    move $s3,$zero
#   for(int f = 0; f < numRows; f++) {
for_row:

    blt $s2,$s4,for_column
    b end
#     for(int c = 0; c < numCol; c++) {
for_column:
#       int value = mat[f][c];
        mult $t0,$s2,$s4
        lw $s0,$t0($s1)
#       std::cout << "\nmat["  << f << "," << c << "] = " << value;
        li $v0,4
        la $a0,str_value
        syscall
        li $v0,5
        la $a0,$s0
        syscall

        addi $s3,$s3,1
        blt $s3,$s5,for_column
        addi $s2,$s2
        b for_row
#     }
#   }
end:
#   std::cout << "\nEnd of program\n";
    li $v0,4
    la $a0,str_end
    syscall
# }
    li $v0,10
    syscall
