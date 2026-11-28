# PR2 Computer Principles
# Author: Cristhian Adoney Cruz Delgado
# Date: 7/03/2024

# Register file
# $s0 -> speed
# $s1 -> time
# $s2 -> maximum speed
# $s3 -> maximum time
# $s4 -> answer
# $f20 -> maximum distance
# $f22 -> speed as double
# $f24 -> metres

	.data
str_title: .asciiz "\nPR2 Maximum distance calculation. Enter a value less than or equal to 0 to finish.\n"
str_speed: .asciiz "\nSpeed (km/h)? "
str_time: .asciiz "\nTime (seconds)? "
str_max_speed: .asciiz "\nSpeed of the vehicle that covered the longest distance (km/h): "
str_max_time: .asciiz "\nTime taken to cover it (s): "
str_max_dist: .asciiz "\nDistance covered (m):  "
str_continue: .asciiz "\nRun again? (0 to exit, any other integer to continue): "
str_end: .asciiz "\nEND OF PROGRAM.\n"

	.text
# #include<iostream>
# int main(void) {
main:
#     int speed,time,max_v = 0,max_t = 0,answer;
	move $s2,$zero
	move $s3,$zero
#     float maxdist = 0;
	li.d $f20,0.0
#     std::cout << "\nPR2 Maximum distance calculation. Enter a value less than or equal to 0 to finish.\n";
	li $v0,4
	la $a0,str_title
	syscall
#     do {
do_while:
#         do {
do_while_true:
#             std::cout << "\nSpeed (km/h)? ";
		li $v0,4
		la $a0,str_speed
		syscall
#             std::cin >> speed;
		li $v0,3
		syscall
		move $s0,$v0
#             if (speed <= 0) break;
if1:		blez $s0,end_do_while_true
#             std::cout << "\nTime (seconds)? ";
		li $v0,4
		la $a0,str_time
		syscall
#             std::cin >> time;
		li $v0,3
		syscall
		move $s1,$v0
#             if (time<=0) break;
if2:		blez $s1,end_do_while_true
#             // convert km/h to metres per second
#             float speed_mps = float(speed) * (1000.0/3600.0);
#             float metres = speed_mps * float(time);
#             if (metres >= maxdist) {
if3:		c.lt.d $f24,$f20
		bc1t do_while_true
#                 maxdist = metres;
		mov.d $f20,$f24
#                 max_v = speed;
		move $s2,$s0
#                 max_t = time;
		move $s3,$s1
#             }
#         } while (true);
while_true:
		b do_while_true
end_do_while_true:
#         std::cout << "\nSpeed of the vehicle that covered the longest distance (km/h): "
	li $v0,4
	la $a0,str_max_speed
	syscall
#         << max_v;
	li $v0,1
	move $a0,$s2
	syscall
#         std::cout << "\nTime taken to cover it (s): "
	li $v0,4
	la $a0,str_max_time
	syscall
#         << max_t;
	li $v0,1
	move $a0,$s3
	syscall
#         std::cout << "\nDistance covered (m):  "
	li $v0,4
	la $a0,str_max_dist
	syscall
#         << maxdist;
	li $v0,2
	mov.d $f12,$f20
	syscall
#         std::cout << "\nRun again? (0 to exit, any other integer to continue): ";
	li $v0,4
	la $a0,str_continue
	syscall
#         std::cin >> answer;
	li $v0,3
	syscall
	move $s4,$v0
#     } while (answer != 0);
while:
	bnez $s4,do_while
#     std::cout << "\nEND OF PROGRAM.\n";
	li $v0,4
	la $a0,str_end
	syscall
	li $v0,10
	syscall
# }
