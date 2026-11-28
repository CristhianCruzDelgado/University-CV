nElements = 10
size = 4
        .data

data1:  .word 5
data2:  .float 3.2
data3:  .double 3.1416
data4:  .word 7,1,4,2,6,8,1,9,3,6
sum:   .word 0

        .text
main:
    lw $t0,data1 # load
    addi $t0,1
    sw $t0,data1  # store

    l.s $f6,data2 # load
    add.s $f6,$f6,$f6
    s.s $f6,data2 # store

    l.d $f6,data3 # load
    add.d $f6,$f6,$f6
    s.d $f6,data3 # store

    la $t1,data4
    lw $t0,20($t1)

    #$t1 -> base
    la $t1,data4
    #$t2 -> index
    mul $t2,$t2,size
    add $t2,$t2,$t1
    lw $t2,0($t2)

    li $v0,10
    syscall

C++:

int main() {
  const int n = 5;
  int v[n] = {3, 2, 1, 6, 4};
  int i, sum = 0;
  for (i = 0; i < n; ++i) {
    sum += v[i];
  }
  return 0;
}

Assembly:

# Variables:
# i -> $t1
# sum -> $s0
N = 5
size = 4
        .data
v:  .word 3,2,1,6,4
        .text
main:
    move $zero,$s0
    move $zero,$t1
    # $t2 -> base
    la $t2,v
for:    bge $t1,N,end_for
        # la $t2,v | moved out of the loop
        # more efficient
        lw $t3,0($t2)
        add $s0,$s0,$t3
        addi $t2,size

        addi $t1,1
        j for
end_for:
    li $v0,10
    syscall

# less efficient
    # mul $t3,$t1,size
    # add $t3,$t3,$t2
    # lw $t3,0($t3)
    # add $d0,$s0,$t3

assembly with matrices

nRow = 2
nColumn = 5
size = 4

#Variables
#s0 -> sum
#s1 -> first element of the matrix

#t0 -> row index
#t1 -> column index
#t2 -> elementSize
#t3 -> number of columns
#t4 -> number of rows
#t5 -> size
#t6 -> matrix element

        .data
matrix: .word 0,1,2,3,4
        .word 5,6,7,8,9
sum:   .word 0

        .text #2
main:
        move $s0,$zero
        la $s1,matrix

        li $t3,nColumn
        li $t4,nRow
        mult $t5,$t4,$t3
loop:
                lw $t6,0($s1)
                add $s0,$s0,$t6
                addi $s1,$s1,elementSize

                addi $t0,$t0,1
                blt $t0,$t1,loop

                sw $s0,sum

        li $v0,10
        syscall

        .text #1
main:
        move $s0,$zero
        la $s1,matrix

        move $t0,$zero
        move $t1,$zero
        li $t2,elementSize
        li $t3,nColumn

#change row => first column
loop1:
#change column => advance by one
#and move down one row
loop2:
                #formula
                #inefficient

        li $v0,10
        syscall
