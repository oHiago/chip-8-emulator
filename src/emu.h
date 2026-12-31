#pragma once

#include "types.h"

class Chip8 {
public:
    Chip8();

private:
    Byte memory[4096];
    Byte display[64][32];
    Word pilha[16];
    Byte SP = 0;
    Word PC = 0x200;


    void clearDisplay();
    void push(Word address);
    Word pop();
    void CicloBusca();
};