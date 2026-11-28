# /*
# Author: Cristhian Adoney Cruz Delgado
# Variable mapping
# x -> $s0
# c -> $s1
# remainder -> $t0
# count -> $s2
#
# hi -> remainder || lo -> quotient
# */

	.data
title:	.asciiz "This program counts how many times a digit appears in a positive integer.\n"
ask_number:	.asciiz "Enter a positive integer (enter a negative number to end the program): "
ask_digit:	.asciiz "Enter the digit (0-9, enter anything else to end the program): "
count	.asciiz "Number of times the digit appears in the number: "
end:	.asciiz "End of program.\n"

	.text
main:

# #include <iostream>
# int main() {
#    int x, c;
#    int count = 0;

#     while (true) {
while:
#         std::cout << "This program counts how many times a digit appears in a positive integer.\n";
#         std::cout << "Enter a positive integer (enter a negative number to end the program): ";
	li $v0,4
	la $a0,title
	syscall
	li $v0,4
	la $a0,ask_number
	syscall
#         std::cin >> x;
	li $v0,5
	syscall
	move $s0,$v0

#         if (x < 0) break;
	bltz $s0,,end_while

#         std::cout << "Enter the digit (0-9, enter anything else to end the program): ";
	li $v0,4
	la $a0,ask_digit
	syscall
#         std::cin >> c;
	li $v0,5
	syscall
	move $s1,$v0

#         if ((c < 0) || (c > 9)) break;
	bltz $s1,end_while
	bgt $s1,9,end_while
#         count = 0;
	li $s2,$zero
#         int remainder;
#         while ( x != 0 ) {
	while2:	beqz $s0,end_while2
#             remainder = x % 10;
#             x /= 10;
		li $t1,10
		div $s0,$t1
		mfhi $t0
		mflo $s0
#             if ( remainder == c ) count++;
		bne $t0,$s1,if
			addi $s2,1
		end if:
#         }
		j while2
	end_while2:
#         std::cout << "Number of times the digit appears in the number: " << count << std::endl;
	li $v0,4
	la $a0,count
	syscall
	li $v0,1
	move $a0,$s2
	syscall
	li $v0,11
	li $a0,10
	syscall
	j while
#     }
end_while:
#     std::cout << "End of program.\n";
#     return 0;
	li $v0,4
	la $a0,end
	syscall
	li $v0,10
	syscall
# }
