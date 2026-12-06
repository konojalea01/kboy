#include <stdio.h>
#include <stdint.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "romloader.h"
#include "validpath.h"

#define FLAGNUMBER 3
#define MAXFLAGLEN 3

int main(int argc, char *argv[]){

  if (argc < 2){
    fprintf(stderr, "Usage: %s <rom_file> [-v]\n", argv[0]);
    return 1;
  }

  const char flags[FLAGNUMBER][MAXFLAGLEN] = {"-v", "-h", "-c"};

  bool verbose_flag = false;
  bool hex_flag = false;
  bool counter_flag = false;

  bool end_flag = false;

  if (argc > 2) {
    for (int i = 2 ; i < argc ; i++){
      
      for (int j = 0 ; j < FLAGNUMBER ; j++) {

        if (strcmp(argv[i],flags[j]) == 0){
          
          if (strcmp(argv[i],flags[0]) == 0) {
            verbose_flag = true;
          }

          if (strcmp(argv[i],flags[1]) == 0) {
            hex_flag = true;
          }

          if (strcmp(argv[i], flags[2]) == 0) {
            counter_flag = true;
          }

        }

      }

    }

  }

  if(!isValidPath(argv[1])){
    fprintf(stderr, "Error: invalid path or file: %s\n", argv[1]);
    return 1;
  }

  size_t rom_size = 0;

  uint8_t *rom = loadrom(argv[1], &rom_size);

  if (!rom) {
    fprintf(stderr, "Error: ROM not loaded correctly.\n");
    return 1;
  }

  if (verbose_flag) {
    printf("A GameBoy ROM cartridge with a whoping %zu KB in size!. \n",rom_size/1024);
  }
  
  //Workarea start
  
  //printf("%02X", rom[0]);
  
  //long int pc = 0;

  size_t pc = 0;
  
  while(!end_flag && pc <= rom_size) {
  //printf("PC : %04lX\tHEX : %02X\t", pc, rom[pc]);} 

  if (counter_flag) {
    printf("PC : %04lX\t", pc);
  }

  if (hex_flag) {
    printf("HEX : %02X\t", rom[pc]);
  }  

  switch (rom[pc]) {
      case 0x00:
	printf("NOP\n");
	pc++;
	break;
      case 0x01:
	printf("LD BC, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0x02:
	printf("LD (BC), A\n");
	pc++;
	break;
      case 0x03:
	printf("INC BC\n");
	pc++;
	break;
      case 0x04:
	printf("INC B\n");
	pc++;
	break;
      case 0x05:
        printf("DEC B\n");
        pc++;
        break;
      case 0x06:
        printf("LD B, $%02X\n", rom[pc + 1]);
        pc++;
        pc++;
        break;
      case 0x07:
	printf("RLCA\n");
	pc++;
	break;
      case 0x08:
	printf("LD ($%02X%02X), SP\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0x09:
	printf("ADD HL, BC\n");
	pc++;
	break;
      case 0x0A:
	printf("LD A, (BC)\n");
	pc++;
	break;
      case 0x0B:
	printf("DEC BC\n");
	pc++;
	break;
      case 0x0C:
	printf("INC C\n");
	pc++;
	break;
      case 0x0D:
	printf("DEC C\n");
	pc++;
	break;
      case 0x0E:
        printf("LD C, $%02X\n", rom[pc + 1]);
        pc++;
        pc++;
        break;
      case 0x0F:
	printf("RRCA\n");
	pc++;
	break;
      case 0x10:
	printf("STOP $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x11:
	printf("LD DE, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0x12:
	printf("LD (DE), A\n");
	pc++;
	break;
      case 0x13:
	printf("INC DE\n");
	pc++;
	break;
      case 0x14:
	printf("INC D\n");
	pc++;
	break;
      case 0x15:
	printf("DEC D\n");
	pc++;
	break;
      case 0x16:
	printf("LD D, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x17:
	printf("RLA\n");
	pc++;
	break;
      case 0x18:
	printf("JR $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x19:
	printf("ADD HL, DE\n");
	pc++;
	break;
      case 0x1A:
	printf("LD A, (DE)\n");
	pc++;
	break;
      case 0x1B:
	printf("DEC DE\n");
	pc++;
	break;
      case 0x1C:
	printf("INC E\n");
	pc++;
	break;
      case 0x1D:
	printf("DEC E\n");
	pc++;
	break;
      case 0x1E:
	printf("LD E, $%02X\n", rom[pc + 1]);
	pc++;
  pc++;
	break;
      case 0x1F:
	printf("RRA\n");
	pc++;
	break;
      case 0x20:
	printf("JR NZ, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x21:
        printf("LD HL, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
        pc++;
        pc++;
        pc++;
        break;
      case 0x22:
	printf("LD (HL+), A\n");
	pc++;
	break;
      case 0x23:
	printf("INC HL\n");
	pc++;
	break;
      case 0x24:
	printf("INC H\n");
	pc++;
	break;
      case 0x25:
	printf("DEC H\n");
	pc++;
	break;
      case 0x26:
	printf("LD H, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x27:
	printf("DAA\n");
	pc++;
	break;
      case 0x28:
	printf("JR Z, %02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x29:
	printf("ADD HL, HL\n");
	pc++;
	break;
      case 0x2A:
	printf("LD A, (HL+)\n");
	pc++;
	break;
      case 0x2B:
	printf("DEC HL\n");
	pc++;
	break;
      case 0x2C:
	printf("INC L\n");
	pc++;
	break;
      case 0x2D:
	printf("DEC L\n");
	pc++;
	break;
      case 0x2E:
	printf("LD L, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x2F:
	printf("CPL\n");
	pc++;
	break;
      case 0x30:
	printf("JMP NC, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x31:
	printf("LD SP, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0x32:
        printf("LD (HL-),A\n");
        pc++;
        break;
      case 0x33:
	printf("INC SP\n");
	pc++;
	break;
      case 0x34:
	printf("INC (HL)\n");
	pc++;
	break;
      case 0x35:
	printf("DEC (HL)\n");
	pc++;
	break;
      case 0x36:
	printf("LD (HL), $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x37:
	printf("SCF\n");
	pc++;
	break;
      case 0x38:
	printf("JR C, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x39:
	printf("ADD HL, SP\n");
	pc++;
	break;
      case 0x3A:
	printf("LD A, (HL-)\n");
	pc++;
	break;
      case 0x3B:
	printf("DEC SP\n");
	pc++;
	break;
      case 0x3C:
	printf("INC A\n");
	pc++;
	break;
      case 0x3D:
	printf("DEC A\n");
	pc++;
	break;
      case 0x3E:
	printf("LD A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0x3F:
	printf("CCF\n");
	pc++;
	break;
      case 0x40:
	printf("LD B, B\n");
	pc++;
	break;
      case 0x41:
	printf("LD B, C\n");
	pc++;
	break;
      case 0x42:
	printf("LD B, D\n");
	pc++;
	break;
      case 0x43:
	printf("LD B, E\n");
	pc++;
	break;
      case 0x44:
	printf("LD B, H\n");
	pc++;
	break;
      case 0x45:
	printf("LD B, L\n");
	pc++;
	break;
      case 0x46:
	printf("LD B, (HL)\n");
	pc++;
	break;
      case 0x47:
	printf("LD B, A\n");
	pc++;
	break;
      case 0x48:
	printf("LD C, B\n");
	pc++;
	break;
      case 0x49:
	printf("LD C, C\n");
	pc++;
	break;
      case 0x4A:
	printf("LD C, D\n");
	pc++;
	break;
      case 0x4B:
	printf("LD C, E\n");
	pc++;
	break;
      case 0x4C:
	printf("LD C, H\n");
	pc++;
	break;
      case 0x4D:
	printf("LD C, L\n");
	pc++;
	break;
      case 0x4E:
	printf("LD C, (HL)\n");
	pc++;
	break;
      case 0x4F:
	printf("LD C, A\n");
	pc++;
	break;
      case 0x50:
	printf("LD D, B\n");
	pc++;
	break;
      case 0x51:
	printf("LD D. C\n");
	pc++;
	break;
      case 0x52:
	printf("LD D, D\n");
	pc++;
	break;
      case 0x53:
	printf("LD D, E\n");
	pc++;
	break;
      case 0x54:
	printf("LD D, H\n");
	pc++;
	break;
      case 0x55:
	printf("LD D, L\n");
	pc++;
	break;
      case 0x56:
	printf("LD D, (HL)\n");
	pc++;
	break;
      case 0x57:
	printf("LD D, A\n");
	pc++;
	break;
      case 0x58:
	printf("LD E, B\n");
	pc++;
	break;
      case 0x59:
	printf("LD E, C\n");
	pc++;
	break;
      case 0x5A:
	printf("LD E, D\n");
	pc++;
	break;
      case 0x5B:
	printf("LD E, E\n");
	pc++;
	break;
      case 0x5C:
	printf("LD E, H\n");
	pc++;
	break;
      case 0x5D:
	printf("LD E, L\n");
	pc++;
	break;
      case 0x5E:
	printf("LD E, (HL)\n");
	pc++;
	break;
      case 0x5F:
	printf("LD E, A\n");
	pc++;
	break;
      case 0x60:
	printf("LD H, B\n");
	pc++;
	break;
      case 0x61:
	printf("LD H, C\n");
	pc++;
	break;
      case 0x62:
	printf("LD H, D\n");
	pc++;
	break;
      case 0x63:
	printf("LD H, E\n");
	pc++;
	break;
      case 0x64:
	printf("LD H, H\n");
	pc++;
	break;
      case 0x65:
	printf("LD H, L\n");
	pc++;
	break;
      case 0x66:
	printf("LD H, (HL)\n");
	pc++;
	break;
      case 0x67:
	printf("LD H, A\n");
	pc++;
	break;
      case 0x68:
	printf("LD L, B\n");
	pc++;
	break;
      case 0x69:
	printf("LD L, C\n");
	pc++;
	break;
      case 0x6A:
	printf("LD L, D\n");
	pc++;
	break;
      case 0x6B:
	printf("LD L, E\n");
	pc++;
	break;
      case 0x6C:
	printf("LD L, H\n");
	pc++;
	break;
      case 0x6D:
	printf("LD L, L\n");
	pc++;
	break;
      case 0x6E:
	printf("LD L, (HL)\n");
	pc++;
	break;
      case 0x6F:
	printf("LD L, A\n");
	pc++;
	break;
      case 0x70:
	printf("LD (HL), B\n");
	pc++;
	break;
      case 0x71:
	printf("LD (HL), C\n");
	pc++;
	break;
      case 0x72:
	printf("LD (HL), D\n");
	pc++;
	break;
      case 0x73:
	printf("LD (HL), E\n");
	pc++;
	break;
      case 0x74:
	printf("LD (HL), H\n");
	pc++;
	break;
      case 0x75:
	printf("LD (HL), L\n");
	pc++;
	break;
      case 0x76:
	printf("HALT\n");
	pc++;
	break;
      case 0x77:
	printf("LD (HL), A\n");
	pc++;
	break;
      case 0x78:
	printf("LD A, B\n");
	pc++;
	break;
      case 0x79:
	printf("LD A, C\n");
	pc++;
	break;
      case 0x7A:
	printf("LD A, D\n");
	pc++;
	break;
      case 0x7B:
	printf("LD A, E\n");
	pc++;
	break;
      case 0x7C:
	printf("LD A, H\n");
	pc++;
	break;
      case 0x7D:
	printf("LD A, L\n");
	pc++;
	break;
      case 0x7E:
	printf("LD A, (HL)\n");
	pc++;
	break;
      case 0x7F:
	printf("LD A, A\n");
	pc++;
	break;
      case 0x80:
	printf("ADD A, B\n");
	pc++;
	break;
      case 0x81:
	printf("ADD A, C\n");
	pc++;
	break;
      case 0x82:
	printf("ADD A, D\n");
	pc++;
	break;
      case 0x83:
	printf("ADD A, E\n");
	pc++;
	break;
      case 0x84:
	printf("ADD A, H\n");
	pc++;
	break;
      case 0x85:
	printf("ADD A, L\n");
	pc++;
	break;
      case 0x86:
	printf("ADD A, (HL)\n");
	pc++;
	break;
      case 0x87:
	printf("ADD A, A\n");
	pc++;
	break;
      case 0x88:
	printf("ADC A, B\n");
	pc++;
	break;
      case 0x89:
	printf("ADC A, C\n");
	pc++;
	break;
      case 0x8A:
	printf("ADC A, D\n");
	pc++;
	break;
      case 0x8B:
	printf("ADC A, E\n");
	pc++;
	break;
      case 0x8C:
	printf("ADC A, H\n");
	pc++;
	break;
      case 0x8D:
	printf("ADC A, L\n");
	pc++;
	break;
      case 0x8E:
	printf("ADC A, (HL)\n");
	pc++;
	break;
      case 0x8F:
	printf("ADC A, A\n");
	pc++;
	break;
      case 0x90:
	printf("SUB A, B\n");
	pc++;
	break;
      case 0x91:
	printf("SUB A, C\n");
	pc++;
	break;
      case 0x92:
	printf("SUB A, D\n");
	pc++;
	break;
      case 0x93:
	printf("SUB A, E\n");
	pc++;
	break;
      case 0x94:
	printf("SUB A, H\n");
	pc++;
	break;
      case 0x95:
	printf("SUB A, L\n");
	pc++;
	break;
      case 0x96:
	printf("SUB A, (HL)\n");
	pc++;
	break;
      case 0x97:
	printf("SUB A, A\n");
	pc++;
	break;
      case 0x98:
	printf("SBC A, B\n");
	pc++;
	break;
      case 0x99:
	printf("SBC A, C\n");
	pc++;
	break;
      case 0x9A:
	printf("SBC A, D\n");
	pc++;
	break;
      case 0x9B:
	printf("LD E, E\n");
	pc++;
	break;
      case 0x9C:
	printf("SBC A, H\n");
	pc++;
	break;
      case 0x9D:
	printf("SBC A, L\n");
	pc++;
	break;
      case 0x9E:
	printf("SBC A, (HL)\n");
	pc++;
	break;
      case 0x9F:
	printf("SBC A, A\n");
	pc++;
	break;
      case 0xA0:
	printf("AND A, B\n");
	pc++;
	break;
      case 0xA1:
	printf("AND A, C\n");
	pc++;
	break;
      case 0xA2:
	printf("AND A, D\n");
	pc++;
	break;
      case 0xA3:
	printf("AND A, E\n");
	pc++;
	break;
      case 0xA4:
	printf("AND A, H\n");
	pc++;
	break;
      case 0xA5:
	printf("AND A, L\n");
	pc++;
	break;
      case 0xA6:
	printf("AND A, (HL)\n");
	pc++;
	break;
      case 0xA7:
	printf("AND A, A\n");
	pc++;
	break;
      case 0xA8:
	printf("XOR A, B\n");
	pc++;
	break;
      case 0xA9:
	printf("XOR A, C\n");
	pc++;
	break;
      case 0xAA:
	printf("XOR A, D\n");
	pc++;
	break;
      case 0xAB:
	printf("XOR A, E\n");
	pc++;
	break;
      case 0xAC:
	printf("XOR A, H\n");
	pc++;
	break;
      case 0xAD:
	printf("XOR A, L\n");
	pc++;
	break;
      case 0xAE:
	printf("XOR A, (HL)\n");
	pc++;
	break;
      case 0xAF:
        printf("XOR A\n");
        pc++;
        break;
      case 0xB0:
	printf("OR A, B\n");
	pc++;
	break;
      case 0xB1:
	printf("OR A, C\n");
	pc++;
	break;
      case 0xB2:
	printf("OR A, D\n");
	pc++;
	break;
      case 0xB3:
	printf("OR A, E\n");
	pc++;
	break;
      case 0xB4:
	printf("OR A, H\n");
	pc++;
	break;
      case 0xB5:
	printf("OR A, L\n");
	pc++;
	break;
      case 0xB6:
	printf("OR A, (HL)\n");
	pc++;
	break;
      case 0xB7:
	printf("OR A, A\n");
	pc++;
	break;
      case 0xB8:
	printf("CP A, B\n");
	pc++;
	break;
      case 0xB9:
	printf("CP A, C\n");
	pc++;
	break;
      case 0xBA:
	printf("CP A, D\n");
	pc++;
	break;
      case 0xBB:
	printf("CP A, E\n");
	pc++;
	break;
      case 0xBC:
	printf("CP A, H\n");
	pc++;
	break;
      case 0xBD:
	printf("CP A, L\n");
	pc++;
	break;
      case 0xBE:
	printf("CP A, (HL)\n");
	pc++;
	break;
      case 0xBF:
	printf("CP A, A\n");
	pc++;
	break;
      case 0xC0:
	printf("RET NZ\n");
	pc++;
	break;
      case 0xC1:
	printf("POP BC\n");
	pc++;
	break;
      case 0xC2:
	printf("JP NZ, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xC3:
        printf("JMP $%02X%02X\n",rom[pc + 2], rom[pc + 1]);
        // pc = ((uint16_t)rom[pc + 2] << 8) | (uint16_t)rom[pc + 1];
	pc++;
	pc++;
	pc++;
        break;
      case 0xC4:
	printf("CALL NZ, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xC5:
	printf("PUSH BC\n");
	pc++;
	break;
      case 0xC6:
	printf("ADD A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xC7:
	printf("RST $00\n");
	pc++;
	break;
      case 0xC8:
	printf("RET Z\n");
	pc++;
	break;
      case 0xC9:
	printf("RET\n");
	pc++;
	break;
      case 0xCA:
	printf("JP Z, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xCB:
	printf("PREFIX $%02X\n", rom[pc + 1]);
	pc++;

  switch (rom[pc]) {

    case 0x07:
      printf("RLC A\n");
      pc++;
      break;
    case 0x1A:
      printf("RR D\n");
      pc++;
      break;
    case 0x1B:
      printf("RR E\n");
      pc++;
      break;
    case 0x27:
      printf("SLA A\n");
      pc++;
      break;
    default:
      printf("$%02X Opcode not mapped\n", rom[pc]);
      pc++;
      break;

  }

	break;
      case 0xCC:
	printf("CALL Z, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xCD:
	printf("CALL $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	//pc = ((uint16_t)rom[pc + 2] << 8) | (uint16_t)rom[pc + 1];
	break;
      case 0xCE:
	printf("ADC A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xCF:
	printf("RST $08\n");
	pc++;
	break;
      case 0xD0:
	printf("RET NC\n");
	pc++;
	break;
      case 0xD1:
	printf("POP DE\n");
	pc++;
	break;
      case 0xD2:
	printf("JP NC, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xD3:
	printf(" - \n");
	pc++;
	break;
      case 0xD4:
	printf("CALL NC, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xD5:
	printf("PUSH DE\n");
	pc++;
	break;
      case 0xD6:
	printf("SUB A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xD7:
	printf("RST $10\n");
	pc++;
	break;
      case 0xD8:
	printf("RET C\n");
	pc++;
	break;
      case 0xD9:
	printf("RETI\n");
	pc++;
	break;
      case 0xDA:
	printf("JP C, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xDB:
	printf(" - \n");
	pc++;
	break;
      case 0xDC:
	printf("CALL C, $%02X%02X\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xDD:
	printf(" - \n");
	pc++;
	break;
      case 0xDE:
	printf("SBC A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xDF:
	printf("RST $18\n");
	pc++;
	break;
      case 0xE0:
	printf("LDH $%02X, A\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xE1:
	printf("POP HL\n");
	pc++;
	break;
      case 0xE2:
	printf("LDH (C), A\n");
	pc++;
	break;
      case 0xE3:
	printf(" - \n");
	pc++;
	break;
      case 0xE4:
	printf(" - \n");
	pc++;
	break;
      case 0xE5:
	printf("PUSH HL\n");
	pc++;
	break;
      case 0xE6:
	printf("AND A, %02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xE7:
	printf("RST $20\n");
	pc++;
	break;
      case 0xE8:
	printf("ADD SP, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xE9:
	printf("JP HL\n");
	pc++;
	break;
      case 0xEA:
	printf("LD ($%02X%02X), A\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xEB:
	printf(" - \n");
	pc++;
	break;
      case 0xEC:
	printf(" - \n");
	pc++;
	break;
      case 0xED:
	printf(" - \n");
	pc++;
	break;
      case 0xEE:
	printf("XOR A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xEF:
	printf("RST $28\n");
	pc++;
	break;
      case 0xF0:
	printf("LDH A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xF1:
	printf("POP AF\n");
	pc++;
	break;
      case 0xF2:
	printf("LDH A, (C)\n");
	pc++;
	break;
      case 0xF3:
	printf("DI\n");
	pc++;
	break;
      case 0xF4:
	printf(" - \n");
	pc++;
	break;
      case 0xF5:
	printf("PUSH AF\n");
	pc++;
	break;
      case 0xF6:
	printf("OR A, $%02X\n", rom[pc + 1]);
	pc++;
  pc++;
	break;
      case 0xF7:
	printf("RST $30\n");
	pc++;
	break;
      case 0xF8:
	printf("LD HL, SP + $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xF9:
	printf("LD SP, HL\n");
	pc++;
	break;
      case 0xFA:
	printf("LD A, ($%02X%02X)\n", rom[pc + 2], rom[pc + 1]);
	pc++;
	pc++;
	pc++;
	break;
      case 0xFB:
	printf("EI\n");
	pc++;
	break;
      case 0xFC:
	printf(" - \n");
	pc++;
	break;
      case 0xFD:
	printf(" - \n");
	pc++;
	break;
      case 0xFE:
	printf("CP A, $%02X\n", rom[pc + 1]);
	pc++;
	pc++;
	break;
      case 0xFF:
	printf("RST 38\n");
	pc++;
	break;
      default:
        printf("$%02X opcode not mapped\n", rom[pc]);
        end_flag = true;
        break;

    }

  }

  //Workarea end

  free(rom);

  printf("\n\nDissasembly Completed :D\n");

}
