/*
 * Test des multiplications, divisions et restes Mini-RISC.
 * On affiche les resultats numeriques, y compris les cas limites.
 * Aucun message de reussite ou d'echec n'est affiche.
 */

/* Ces macros servent seulement a afficher les valeurs. */
    .macro SHOW_DEC etiquette, registre
    la a0, \etiquette
    call print_text
    mv a0, \registre
    call print_dec
    .endm

    .macro SHOW_HEX etiquette, registre
    la a0, \etiquette
    call print_text
    mv a0, \registre
    call print_hex
    .endm


    .section .text
    .globl _start
_start:
    la a0, titre
    call print_text

    /* Multiplications : poids faibles et poids forts. */
    li s0, 13
    li s1, 11
    mul s2, s0, s1
    SHOW_DEC nom_mul_pos, s2

    li s0, -7
    li s1, 6
    mul s2, s0, s1
    SHOW_DEC nom_mul_neg, s2

    li s0, 0x7fffffff
    li s1, 2
    mul s2, s0, s1
    SHOW_DEC nom_mul_dep, s2

    li s0, -1
    li s1, 2
    mulh s2, s0, s1
    SHOW_DEC nom_mulh, s2

    mulhsu s2, s0, s1
    SHOW_DEC nom_mulhsu, s2

    mulhu s2, s0, s1
    SHOW_DEC nom_mulhu, s2

    li s0, 0x80000000
    li s1, 4
    mulhu s2, s0, s1
    SHOW_DEC nom_mulhu_grand, s2

    li s0, 0x80000000
    li s1, 0x80000000
    mulhu s2, s0, s1
    SHOW_HEX nom_mulhu_haut, s2

    /* Divisions et restes habituels. */
    li s0, 100
    li s1, 7
    div s2, s0, s1
    SHOW_DEC nom_div_pos, s2

    divu s2, s0, s1
    SHOW_DEC nom_divu_pos, s2

    rem s2, s0, s1
    SHOW_DEC nom_rem_pos, s2

    remu s2, s0, s1
    SHOW_DEC nom_remu_pos, s2

    li s0, -100
    li s1, 7
    div s2, s0, s1
    SHOW_DEC nom_div_neg, s2

    rem s2, s0, s1
    SHOW_DEC nom_rem_neg, s2

    /* Division par zero : les resultats sont definis par l'ISA. */
    li s0, 100
    li s1, 0
    div s2, s0, s1
    SHOW_DEC nom_div_zero, s2

    divu s2, s0, s1
    SHOW_HEX nom_divu_zero, s2

    rem s2, s0, s1
    SHOW_DEC nom_rem_zero, s2

    remu s2, s0, s1
    SHOW_DEC nom_remu_zero, s2

    /* Cas special : -2147483648 / -1. */
    li s0, 0x80000000
    li s1, -1
    div s2, s0, s1
    SHOW_DEC nom_div_limite, s2

    rem s2, s0, s1
    SHOW_DEC nom_rem_limite, s2

    ebreak

/* Affichage avec les registres du peripherique CharOut. */
print_text:
    li t3, 0x10000000
1:
    lbu t4, 0(a0)
    beq t4, zero, 2f
    sb t4, 0(t3)
    addi a0, a0, 1
    j 1b
2:
    ret

print_dec:
    li t3, 0x10000004
    sw a0, 0(t3)
    j saut_ligne

print_hex:
    li t3, 0x10000008
    sw a0, 0(t3)
    j saut_ligne

saut_ligne:
    li t3, 0x10000000
    li t4, 10
    sb t4, 0(t3)
    ret

    .section .rodata
    .balign 4
titre:            .asciz "OPERATIONS AVANCEES\n"
nom_mul_pos:      .asciz "MUL(13,11) = "
nom_mul_neg:      .asciz "MUL(-7,6) = "
nom_mul_dep:      .asciz "MUL(2147483647,2) = "
nom_mulh:         .asciz "MULH(-1,2) = "
nom_mulhsu:       .asciz "MULHSU(-1,2) = "
nom_mulhu:        .asciz "MULHU(FFFFFFFF,2) = "
nom_mulhu_grand:  .asciz "MULHU(80000000,4) = "
nom_mulhu_haut:   .asciz "MULHU(80000000,80000000) hex = "
nom_div_pos:      .asciz "DIV(100,7) = "
nom_divu_pos:     .asciz "DIVU(100,7) = "
nom_rem_pos:      .asciz "REM(100,7) = "
nom_remu_pos:     .asciz "REMU(100,7) = "
nom_div_neg:      .asciz "DIV(-100,7) = "
nom_rem_neg:      .asciz "REM(-100,7) = "
nom_div_zero:     .asciz "DIV(100,0) = "
nom_divu_zero:    .asciz "DIVU(100,0) hex = "
nom_rem_zero:     .asciz "REM(100,0) = "
nom_remu_zero:    .asciz "REMU(100,0) = "
nom_div_limite:   .asciz "DIV(INT_MIN,-1) = "
nom_rem_limite:   .asciz "REM(INT_MIN,-1) = "
