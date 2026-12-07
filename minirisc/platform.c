#include <stdlib.h>
#include <stdio.h>
#include "platform.h"


platform_t* platform_new()
{
platform_t *plt = malloc(sizeof(platform_t));
if(plt==NULL){
return NULL;
}
plt->memory = calloc(8388608,sizeof(uint32_t));
if(plt->memory==NULL){
free(plt);
return NULL;
}
return plt;
}


void platform_free(platform_t *platform)
{
if (platform == NULL) {
        return;
}
free(platform->memory);
free(platform);
}


int platform_load_program(platform_t *plt, const char *file_name)
{
FILE *f = fopen(file_name, "rb");

if(f==NULL){
return -1;
}

size_t n = fread(plt->memory,1,32*1024*1024,f);

if (ferror(f)) {
  fclose(f);
  return -1;
 }

if (n == 32*1024*1024) {
        int extra = fgetc(f);

        if (extra != EOF || ferror(f)) {
            fclose(f);
            return -1;
        }
    }

fclose(f);
return 0;
}


int platform_read(platform_t *plt, platform_access_type_t access_type, uint32_t addr, uint32_t *data){

if (plt == NULL || plt->memory == NULL || data == NULL) {
    return -1;
}

// Lecture des registres CharOut
if (addr == 0x10000000 ||
    addr == 0x10000004 ||
    addr == 0x10000008) {

    if (access_type != PLATFORM_ACCESS_WORD) {
        return -1;
    }

    *data = 0;
    return 0;
}

if (addr < 0x80000000 || addr >= 0x82000000) {
    return -1;
}

if (access_type == PLATFORM_ACCESS_WORD) {
   if(addr%4 != 0){
   return -1;
}
}

if (access_type == PLATFORM_ACCESS_HALF) {
   if(addr%2 != 0){
   return -1;
}
}

uint32_t indice = (addr - 0x80000000) / 4;
uint32_t word = plt->memory[indice];
uint32_t decalage = (addr - 0x80000000) % 4;

 if (access_type == PLATFORM_ACCESS_WORD) {
    *data = word;
    return 0;
}
 if(access_type == PLATFORM_ACCESS_HALF){
    *data = (word >> (decalage * 8)) & 0xFFFF;
    return 0;
}
 if(access_type == PLATFORM_ACCESS_BYTE){
    *data = (word >> (decalage * 8)) & 0xFF;
    return 0;
}
return -1;

}


int platform_write(platform_t *plt, platform_access_type_t access_type, uint32_t addr, uint32_t data)
{
if (plt == NULL || plt->memory == NULL) {
    return -1;
}

// Peripherique CharOut : afficher un caractere
if (addr == 0x10000000) {
    putchar((int)(data & 0xFFu));
    fflush(stdout);
    return 0;
}

// Afficher un entier signé en décimal
if (addr == 0x10000004) {
    printf("%d", (int32_t)data);
    fflush(stdout);
    return 0;
}

// Afficher un entier non signé en hexadécimal
if (addr == 0x10000008) {
    printf("%x", (unsigned int)data);
    fflush(stdout);
    return 0;
}

if (addr < 0x80000000 || addr >= 0x82000000) {
    return -1;
}

if (access_type == PLATFORM_ACCESS_WORD) {
   if(addr%4 != 0){
   return -1;
}
}

if (access_type == PLATFORM_ACCESS_HALF) {
   if(addr%2 != 0){
   return -1;
}
}

uint32_t indice = (addr - 0x80000000) / 4;
uint32_t word = plt->memory[indice];
uint32_t decalage = (addr - 0x80000000) % 4;

 if (access_type == PLATFORM_ACCESS_WORD) {
    plt->memory[indice] = data;
    return 0;
}
 if(access_type == PLATFORM_ACCESS_HALF){

    word = word & ~(0xFFFFu << (decalage * 8));

    word = word | ((data & 0xFFFFu) << (decalage * 8));

    plt->memory[indice] = word;

    return 0;
}
 if(access_type == PLATFORM_ACCESS_BYTE){

    word = word & ~(0xFFu << (decalage * 8));

    word = word | ((data & 0xFFu) << (decalage * 8));

    plt->memory[indice] = word;

    return 0;
}
return -1;
}


