# dividend --> $s0 | divisor --> $s1 | quotient --> $s2 | remainder --> $s3

	.data
dividend:	.asciiz "Enter the dividend: "
divisor:	.asciiz "Enter the divisor: "
error:		.asciiz "Error. Choose another number."
quotient:	.asciiz "Quotient: "
remainder:		.asciiz "Remainder: "
	.text
main:
	#initialise variables
	move $s0,$zero
	move $s1,$zero

	#dividend
	#print the string
	li $v0,4
	la $a0,dividend
	syscall
	#read an integer
	li $v0,5
	syscall
	#save the value
	move $s0,$v0

	#divisor
	#print the string
	li $v0,4
	la $a0,dividend
	syscall
	#read an integer
	li $v0,5
	syscall
	#save the value
	move $s1,$v0

loop:	beqz $s1
	#print the string
	li $v0,4
	la $a0,error
	syscall
	#read an integer
	li $v0,5
	syscall
	#save the value
	move $s1,$v0
	b loop

	#initialise
	move $s2,$zero
	move $s3,$zero

	div $s2,$s0,$s1
	___ $s3,$s0,$s1
	bnez $s3,if_block
	b else_block

if_block:
	mtc1 $s2,$f20
	cvt.d.w

	#quotient
	#print the string
	li $v0,4
	la $a0,quotient
	syscall
	#print a double
	li $v,3
	la $a0,$f20-$f21
	syscall
	b end

else_block:
	#quotient
	#print the string
	li $v0,4
	la $a0,quotient
	syscall
	#print an integer
	li $v0,1
	la $a0,$s2
	syscall
	b end

end:
	#remainder
	#print the string
	li $v0,4
	la $a0,remainder
	syscall
	#print an integer
	li $v0,1
	la $a0,$s3
	syscall

	li $v0,10
	syscall
