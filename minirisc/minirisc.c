#include <stdlib.h>
#include <stdio.h>
#include "minirisc.h"


minirisc_t* minirisc_new(uint32_t initial_PC, platform_t *platform)
{
minirisc_t *mr = calloc(1,sizeof(minirisc_t));
if (mr == NULL) {
        return NULL;
}
mr -> PC = initial_PC;
mr -> next_PC = initial_PC;
mr -> platform = platform;
return mr;
}


void minirisc_free(minirisc_t *mr)
{
free(mr);
}


void minirisc_fetch(minirisc_t *mr)
{
if(platform_read(mr->platform,PLATFORM_ACCESS_WORD,mr -> PC,&mr -> IR) == -1){
mr -> halt = 1;
mr -> error = 1;
}
}

void minirisc_decode_and_execute(minirisc_t *mr)
{
uint32_t IR = mr->IR;
uint32_t opcode = mr->IR & 0x7F;
uint32_t rd = (IR >> 7) & 0x1F;
uint32_t rs1 = (mr->IR >> 12) & 0x1F;
uint32_t rs2 = (IR >> 17) & 0x1F;
int32_t imm = ((int32_t)mr->IR) >> 20;

// Format B : immédiat signé de 13 bits
    // Le bit 0 est toujours égal à zéro
    uint32_t imm_b = (uint32_t)imm * 2u;

    // Format J : immédiat signé de 21 bits
    int32_t imm_j = ((int32_t)IR) >> 12;
    uint32_t offset_j = (uint32_t)imm_j * 2u;

    // Valeurs des registres source
    uint32_t a = mr->regs[rs1];
    uint32_t b = mr->regs[rs2];

    // Dans les formats S et B, rs2 est aux bits 7-11
    uint32_t b_store = mr->regs[rd];

    uint32_t result = 0;
    uint32_t addr;
    uint32_t value;

    int write_rd = 1;

    // Par défaut, passer à l'instruction suivante
    mr->next_PC = mr->PC + 4;

    switch (opcode)
    {
        // =====================================
        // 1. CONSTANTES ET ADRESSES
        // =====================================

        case 0x01: // LUI
            result = IR & 0xFFFFF000u;
            break;

        case 0x02: // AUIPC
            result = mr->PC + (IR & 0xFFFFF000u);
            break;

        // =====================================
        // 2. SAUTS
        // =====================================

        case 0x03: // JAL
            result = mr->PC + 4;
            mr->next_PC = mr->PC + offset_j;
            break;

        case 0x04: // JALR
            result = mr->PC + 4;
            mr->next_PC = (a + (uint32_t)imm) & ~1u;
            break;

        // =====================================
        // 3. BRANCHEMENTS CONDITIONNELS
        // =====================================

        case 0x05: // BEQ
            if (a == b_store)
                mr->next_PC = mr->PC + imm_b;
            write_rd = 0;
            break;

        case 0x06: // BNE
            if (a != b_store)
                mr->next_PC = mr->PC + imm_b;
            write_rd = 0;
            break;

        case 0x07: // BLT
            if ((int32_t)a < (int32_t)b_store)
                mr->next_PC = mr->PC + imm_b;
            write_rd = 0;
            break;

        case 0x08: // BGE
            if ((int32_t)a >= (int32_t)b_store)
                mr->next_PC = mr->PC + imm_b;
            write_rd = 0;
            break;

        case 0x09: // BLTU
            if (a < b_store)
                mr->next_PC = mr->PC + imm_b;
            write_rd = 0;
            break;

        case 0x0A: // BGEU
            if (a >= b_store)
                mr->next_PC = mr->PC + imm_b;
            write_rd = 0;
            break;

        // =====================================
        // 4. LECTURES MEMOIRE
        // =====================================

        case 0x0B: // LB
        case 0x0C: // LH
        case 0x0D: // LW
        case 0x0E: // LBU
        case 0x0F: // LHU
        {
            addr = a + (uint32_t)imm;
            value = 0;

            platform_access_type_t type;

            if (opcode == 0x0B || opcode == 0x0E)
                type = PLATFORM_ACCESS_BYTE;
            else if (opcode == 0x0C || opcode == 0x0F)
                type = PLATFORM_ACCESS_HALF;
            else
                type = PLATFORM_ACCESS_WORD;

            if (platform_read(mr->platform, type,
                              addr, &value) != 0)
                goto erreur;

            // Extension de signe pour LB
            if (opcode == 0x0B && (value & 0x80u))
                value |= 0xFFFFFF00u;

            // Extension de signe pour LH
            if (opcode == 0x0C && (value & 0x8000u))
                value |= 0xFFFF0000u;

            // LBU et LHU conservent les zéros à gauche
            result = value;
            break;
        }

        // =====================================
        // 5. ECRITURES MEMOIRE
        // =====================================

        case 0x10: // SB
        case 0x11: // SH
        case 0x12: // SW
        {
            addr = a + (uint32_t)imm;

            platform_access_type_t type;

            if (opcode == 0x10)
                type = PLATFORM_ACCESS_BYTE;
            else if (opcode == 0x11)
                type = PLATFORM_ACCESS_HALF;
            else
                type = PLATFORM_ACCESS_WORD;

            if (platform_write(mr->platform, type,
                               addr, b_store) != 0)
                goto erreur;

            write_rd = 0;
            break;
        }

        // =====================================
        // 6. OPERATIONS AVEC IMMEDIAT
        // =====================================

        case 0x13: // ADDI
            result = a + (uint32_t)imm;
            break;

        case 0x14: // SLTI
            result = ((int32_t)a < imm);
            break;

        case 0x15: // SLTIU
            result = (a < (uint32_t)imm);
            break;

        case 0x16: // XORI
            result = a ^ (uint32_t)imm;
            break;

        case 0x17: // ORI
            result = a | (uint32_t)imm;
            break;

        case 0x18: // ANDI
            result = a & (uint32_t)imm;
            break;

        case 0x19: // SLLI
            result = a << ((IR >> 20) & 0x1F);
            break;

        case 0x1A: // SRLI
            result = a >> ((IR >> 20) & 0x1F);
            break;

        case 0x1B: // SRAI
            result = (uint32_t)((int32_t)a >>
                                ((IR >> 20) & 0x1F));
            break;

        // =====================================
        // 7. OPERATIONS REGISTRE / REGISTRE
        // =====================================

        case 0x1C: // ADD
            result = a + b;
            break;

        case 0x1D: // SUB
            result = a - b;
            break;

        case 0x1E: // SLL
            result = a << (b & 0x1F);
            break;

        case 0x1F: // SRL
            result = a >> (b & 0x1F);
            break;

        case 0x20: // SRA
            result = (uint32_t)((int32_t)a >>
                                (b & 0x1F));
            break;

        case 0x21: // SLT
            result = ((int32_t)a < (int32_t)b);
            break;

        case 0x22: // SLTU
            result = (a < b);
            break;

        case 0x23: // XOR
            result = a ^ b;
            break;

        case 0x24: // OR
            result = a | b;
            break;

        case 0x25: // AND
            result = a & b;
            break;

        // =====================================
        // 8. INSTRUCTIONS SYSTEME
        // =====================================

        case 0x26: // ECALL
            if (IR != 0x26u)
                goto erreur;

            // Comportement défini dans l'ISA :
            // r10 reçoit -1
            mr->regs[10] = 0xFFFFFFFFu;
            write_rd = 0;
            break;

        case 0x27: // EBREAK
            if (IR != 0x27u)
                goto erreur;

            mr->halt = 1;
            write_rd = 0;
            break;

        // =====================================
        // INSTRUCTIONS 40 A 47 EXCLUES
        // RETI, WFI et CSR*
        // =====================================

        // =====================================
        // 9. MULTIPLICATIONS
        // =====================================

        case 0x38: // MUL
            result = (uint32_t)((uint64_t)a *
                                (uint64_t)b);
            break;

        case 0x39: // MULH (signé * signé)
        {
            int64_t p = (int64_t)(int32_t)a *
                        (int64_t)(int32_t)b;

            result = (uint32_t)((uint64_t)p >> 32);
            break;
        }

        case 0x3A: // MULHSU (signé * non signé)
        {
            int64_t p = (int64_t)(int32_t)a *
                        (int64_t)b;

            result = (uint32_t)((uint64_t)p >> 32);
            break;
        }

        case 0x3B: // MULHU (non signé * non signé)
        {
            uint64_t p = (uint64_t)a * (uint64_t)b;

            result = (uint32_t)(p >> 32);
            break;
        }

        // =====================================
        // 10. DIVISIONS
        // =====================================

        case 0x3C: // DIV
            if (b == 0) {
                result = 0xFFFFFFFFu;
            }
            else if (a == 0x80000000u &&
                     b == 0xFFFFFFFFu) {
                result = a;
            }
            else {
                result = (uint32_t)((int32_t)a /
                                    (int32_t)b);
            }
            break;

        case 0x3D: // DIVU
            if (b == 0)
                result = 0xFFFFFFFFu;
            else
                result = a / b;
            break;

        // =====================================
        // 11. RESTES DE DIVISION
        // =====================================

        case 0x3E: // REM
            if (b == 0) {
                result = a;
            }
            else if (a == 0x80000000u &&
                     b == 0xFFFFFFFFu) {
                result = 0;
            }
            else {
                result = (uint32_t)((int32_t)a %
                                    (int32_t)b);
            }
            break;

        case 0x3F: // REMU
            if (b == 0)
                result = a;
            else
                result = a % b;
            break;

        // =====================================
        // INSTRUCTION INCONNUE
        // =====================================

        default:
            goto erreur;
    }

    // Ecriture du résultat dans le registre destination
    if (write_rd && rd != 0) {
        mr->regs[rd] = result;
    }

    // Le registre x0 doit toujours être nul
    mr->regs[0] = 0;

    // Mise à jour du Program Counter
    mr->PC = mr->next_PC;

    return;

erreur:
    mr->error = 1;
    mr->halt = 1;
}

int minirisc_run(minirisc_t *mr)
{
    if (mr == NULL || mr->platform == NULL) {
        return -1;
    }

    while (mr->halt == 0) {

        minirisc_fetch(mr);

        if (mr->halt != 0) {
            break;
        }

        minirisc_decode_and_execute(mr);
    }

    if (mr->error != 0) {
        return -1;
    }

    return 0;
}
