/*
 * Test des instructions de base du processeur Mini-RISC.
 * Chaque ligne affiche une valeur calculee par le processeur.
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

    li s0, 13
    li s1, 5

    /* Calculs arithmetiques et logiques. */
    add s2, s0, s1
    SHOW_DEC nom_add, s2

    sub s2, s0, s1
    SHOW_DEC nom_sub, s2

    addi s2, s0, -16
    SHOW_DEC nom_addi, s2

    and s2, s0, s1
    SHOW_DEC nom_and, s2

    or s2, s0, s1
    SHOW_DEC nom_or, s2

    xor s2, s0, s1
    SHOW_DEC nom_xor, s2

    slli s2, s0, 3
    SHOW_DEC nom_slli, s2

    srli s2, s0, 1
    SHOW_DEC nom_srli, s2

    li s3, -16
    srai s2, s3, 2
    SHOW_DEC nom_srai, s2

    li s3, -3
    slt s2, s3, s1
    SHOW_DEC nom_slt, s2

    sltu s2, s3, s1
    SHOW_DEC nom_sltu, s2

    /* Le registre zero ne doit pas changer. */
    addi zero, zero, 7
    SHOW_DEC nom_zero, zero

    /* Ecritures et lectures dans la RAM. */
    la s4, zone_memoire
    li s5, 0x12345678
    sw s5, 0(s4)
    lw s2, 0(s4)
    SHOW_HEX nom_sw_lw, s2

    li s5, -1
    sb s5, 4(s4)
    lb s2, 4(s4)
    SHOW_DEC nom_sb_lb, s2

    lbu s2, 4(s4)
    SHOW_DEC nom_sb_lbu, s2

    li s5, 0x8001
    sh s5, 8(s4)
    lh s2, 8(s4)
    SHOW_DEC nom_sh_lh, s2

    lhu s2, 8(s4)
    SHOW_DEC nom_sh_lhu, s2

    /* Branchements : chaque condition ici est vraie. */
    li s2, 0
    beq s0, s0, beq_pris
    j beq_fin
beq_pris:
    li s2, 1
beq_fin:
    SHOW_DEC nom_beq, s2

    li s2, 0
    bne s0, s1, bne_pris
    j bne_fin
bne_pris:
    li s2, 1
bne_fin:
    SHOW_DEC nom_bne, s2

    li s2, 0
    blt s3, s1, blt_pris
    j blt_fin
blt_pris:
    li s2, 1
blt_fin:
    SHOW_DEC nom_blt, s2

    li s2, 0
    bge s0, s1, bge_pris
    j bge_fin
bge_pris:
    li s2, 1
bge_fin:
    SHOW_DEC nom_bge, s2

    li s2, 0
    bltu s1, s0, bltu_pris
    j bltu_fin
bltu_pris:
    li s2, 1
bltu_fin:
    SHOW_DEC nom_bltu, s2

    li s2, 0
    bgeu s0, s1, bgeu_pris
    j bgeu_fin
bgeu_pris:
    li s2, 1
bgeu_fin:
    SHOW_DEC nom_bgeu, s2

    /* Le saut appelle une petite fonction puis revient ici. */
    jal ra, petite_fonction
    SHOW_DEC nom_jal_jalr, s2

    ebreak

petite_fonction:
    li s2, 42
    ret

/* Affichage des textes et des nombres avec le peripherique CharOut. */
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
titre:          .asciz "OPERATIONS DE BASE\n"
nom_add:        .asciz "ADD = "
nom_sub:        .asciz "SUB = "
nom_addi:       .asciz "ADDI = "
nom_and:        .asciz "AND = "
nom_or:         .asciz "OR = "
nom_xor:        .asciz "XOR = "
nom_slli:       .asciz "SLLI = "
nom_srli:       .asciz "SRLI = "
nom_srai:       .asciz "SRAI = "
nom_slt:        .asciz "SLT = "
nom_sltu:       .asciz "SLTU = "
nom_zero:       .asciz "x0 = "
nom_sw_lw:      .asciz "SW/LW (hex) = "
nom_sb_lb:      .asciz "SB/LB = "
nom_sb_lbu:     .asciz "SB/LBU = "
nom_sh_lh:      .asciz "SH/LH = "
nom_sh_lhu:     .asciz "SH/LHU = "
nom_beq:        .asciz "BEQ pris = "
nom_bne:        .asciz "BNE pris = "
nom_blt:        .asciz "BLT pris = "
nom_bge:        .asciz "BGE pris = "
nom_bltu:       .asciz "BLTU pris = "
nom_bgeu:       .asciz "BGEU pris = "
nom_jal_jalr:   .asciz "JAL/JALR = "

    .section .data
    .balign 4
zone_memoire:
    .word 0, 0, 0
