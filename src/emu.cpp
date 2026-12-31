#include <iostream>
#include <stdexcept>
#include "emu.h"
#include "types.h"

const Byte chip8_fontset[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

Chip8::Chip8(){
    for (int i=0;i<80;i++){
        memory[i] = chip8_fontset[i];
    }
}

void Chip8::clearDisplay(){
    for (int i=0;i<64;i++){
        for (int j=0;j<32;j++){
            display[i][j] = 0;
        }
    }
}

void Chip8::push(Word address){
    if (SP >= 16){
        throw std::runtime_error("Pilha cheia");
    }

    pilha[SP] = address;
    SP++;
}

Word Chip8::pop(){
    if (SP == 0){
        throw std::runtime_error("Pilha vazia");
    }
    SP--;
    return pilha[SP];
}

void Chip8::CicloBusca(){
    // busca
    Word instrucao;
    instrucao = memory[PC];
    instrucao = (instrucao << 8);
    instrucao = (instrucao|memory[PC+1]);  
    PC+=2;

    Word opcode = (instrucao >> 12);
    Byte x = (instrucao >> 8) & 0x0F;
    Byte y = (instrucao >> 4) & 0x0F;
    Byte n = instrucao & 0x0F;
    Byte kk = instrucao & 0x00FF;
    Word nnn = instrucao & 0x0FFF;

    switch (opcode){
        case 0x0:
            switch (instrucao){
                case 0x00E0: //CLS: limpa a tela/display
                    clearDisplay();
                    break;
                case 0x00EE: //RET: encerra uma subrotina e retorna
                    PC = pop();
                    break;
            }
            break;
        case 0x1: //JP: transfere a execução para nnn
            PC = nnn;
            break;
        case 0x2: //CALL: chamada de subrotina
            push(PC);
            PC = nnn;
            break;
        case 0x3: 
            if (V[x] == kk)
                PC+=2;
            break;
        case 0x4:
            if (V[x] != kk)
                PC+=2;
            break;
        case 0x5:
            if(n == 0 && V[x] == V[y])
                PC += 2;
            break;
        case 0x6: // LD: atribui o valor de kk em V[x]
            V[x] = kk;
            break;
        case 0x7: //ADD: soma os valores de V[x] e kk
            V[x] = V[x] + kk;
            break;
    }
}