MOV R0, #6
MOV R1, #1
MOV R3, #0

.loop:
MUL R1, R0
SUB R0, #1

MOV R2, R0
SUB R2, #1

; if R2 (--R0) == 0 -> done
JZ R2, .done

; R3 == 0 -> loop
JZ R3, .loop

.done:
MOV M0, R1
