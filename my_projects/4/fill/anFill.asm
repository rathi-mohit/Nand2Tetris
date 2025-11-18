
(LOOP)
    @KBD
    D=M 
    @BLACK
    D;JGT
    @WHITE
    D;JEQ


(BLACK)
    @SCREEN
    D=A
    @i
    M=D
    (LOOP1)
    @i
    D=M
    @KBD
    D=D-A
    @LOOP
    D;JEQ

    @i
    A=M
    M=0
    M=!M

    @i
    M=M+1

    @LOOP1
    D;JMP



(WHITE)
    @SCREEN
    D=A
    @i
    M=D
    (LOOP2)
    @i
    D=M
    @KBD
    D=D-A
    @LOOP
    D;JEQ

    @i
    A=M
    M=0

    @i
    M=M+1

    @LOOP2
    D;JMP